// What the ui package does not offer on Windows: dropping a folder on the window, the mouse's Back and Forward
// buttons, a caption in the panel colour, and files built into the program. Everything here runs on the window's own
// thread: Windows calls the handlers there, and Blood polls them between frames.
#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <ole2.h>
#include <shellapi.h>
#include <stdint.h>
#include <string.h>

extern void *blood_win_hwnd_for_host(uint64_t host);
extern void blood_win_wake_ui(void);

static const unsigned char MARK[] = {
#embed "../../assets/mark-256.png"
};

enum { EV_BACK = 1, EV_FORWARD = 2, EV_HOVER = 4, EV_DROP = 8, EV_LEAVE = 16 };
enum { PATH_CAP = 32768 };
static uint32_t events;
static wchar_t path[PATH_CAP];

static void note(uint32_t ev) {
    events |= ev;
    blood_win_wake_ui();
}

// The first dropped path, if the data holds files.
static BOOL read_path(IDataObject *data) {
    FORMATETC fmt = { CF_HDROP, NULL, DVASPECT_CONTENT, -1, TYMED_HGLOBAL };
    STGMEDIUM med;
    path[0] = 0;
    if (FAILED(data->lpVtbl->GetData(data, &fmt, &med))) return FALSE;
    (void)DragQueryFileW((HDROP)med.hGlobal, 0, path, PATH_CAP);
    ReleaseStgMedium(&med);
    return path[0] != 0;
}

static BOOL wanted;
static HRESULT STDMETHODCALLTYPE dt_query(IDropTarget *t, REFIID id, void **out) {
    if (IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_IDropTarget)) { *out = t; return S_OK; }
    *out = NULL;
    return E_NOINTERFACE;
}
static ULONG STDMETHODCALLTYPE dt_ref(IDropTarget *t) { (void)t; return 1; } // static object, never freed
static HRESULT STDMETHODCALLTYPE dt_enter(IDropTarget *t, IDataObject *data, DWORD keys, POINTL at, DWORD *effect) {
    (void)t; (void)keys; (void)at;
    wanted = read_path(data);
    *effect = wanted ? DROPEFFECT_LINK : DROPEFFECT_NONE;
    if (wanted) note(EV_HOVER);
    return S_OK;
}
static HRESULT STDMETHODCALLTYPE dt_over(IDropTarget *t, DWORD keys, POINTL at, DWORD *effect) {
    (void)t; (void)keys; (void)at;
    *effect = wanted ? DROPEFFECT_LINK : DROPEFFECT_NONE;
    return S_OK;
}
static HRESULT STDMETHODCALLTYPE dt_leave(IDropTarget *t) { (void)t; note(EV_LEAVE); return S_OK; }
static HRESULT STDMETHODCALLTYPE dt_drop(IDropTarget *t, IDataObject *data, DWORD keys, POINTL at, DWORD *effect) {
    (void)t; (void)keys; (void)at;
    BOOL ok = read_path(data);
    *effect = ok ? DROPEFFECT_LINK : DROPEFFECT_NONE;
    note(ok ? EV_DROP : EV_LEAVE);
    return S_OK;
}
static IDropTargetVtbl vtbl = { dt_query, dt_ref, dt_ref, dt_enter, dt_over, dt_leave, dt_drop };
static IDropTarget target = { &vtbl };

static LRESULT CALLBACK proc(HWND h, UINT msg, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR data) {
    (void)data;
    if (msg == WM_XBUTTONUP) {
        note(GET_XBUTTON_WPARAM(w) == XBUTTON1 ? EV_BACK : EV_FORWARD);
        return TRUE;
    }
    if (msg == WM_NCDESTROY) {
        (void)RevokeDragDrop(h);
        (void)RemoveWindowSubclass(h, proc, id);
    }
    return DefSubclassProc(h, msg, w, l);
}

// Hooks the window up once it is open. `caption`, `line` and `text` are COLORREFs (Windows 11; Windows 10 only gets dark mode).
uint32_t spacehunter_attach(uint64_t host, uint32_t caption, uint32_t line, uint32_t text) {
    HWND h = (HWND)blood_win_hwnd_for_host(host);
    if (!h) return 0;
    BOOL dark = TRUE;
    (void)DwmSetWindowAttribute(h, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof dark);
    (void)DwmSetWindowAttribute(h, DWMWA_CAPTION_COLOR, &caption, sizeof caption);
    (void)DwmSetWindowAttribute(h, DWMWA_BORDER_COLOR, &line, sizeof line);
    (void)DwmSetWindowAttribute(h, DWMWA_TEXT_COLOR, &text, sizeof text);
    HICON icon = LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(1));
    if (icon) {
        (void)SendMessageW(h, WM_SETICON, ICON_BIG, (LPARAM)icon);
        (void)SendMessageW(h, WM_SETICON, ICON_SMALL, (LPARAM)icon);
    }
    (void)OleInitialize(NULL);
    (void)RegisterDragDrop(h, &target);
    return SetWindowSubclass(h, proc, 1, 0) ? 1u : 0u;
}

// Events since the last call; the path that goes with EV_HOVER and EV_DROP is copied to `out` (NUL-terminated).
uint32_t spacehunter_poll(wchar_t *out, uint32_t cap) {
    uint32_t ev = events;
    events = 0;
    if ((ev & (EV_HOVER | EV_DROP)) && cap) (void)lstrcpynW(out, path, (int)cap);
    return ev;
}

// Copies a built-in file (0: logo PNG) when `cap` has room; returns its size.
uint32_t spacehunter_asset(uint32_t id, uint8_t *out, uint32_t cap) {
    if (id != 0) return 0;
    if (cap >= sizeof MARK) memcpy(out, MARK, sizeof MARK);
    return sizeof MARK;
}

// Started from Explorer, the console window belongs to this process alone: close it.
void spacehunter_drop_console(void) {
    DWORD ids[2];
    if (GetConsoleProcessList(ids, 2) == 1) (void)FreeConsole();
}
