# SpaceHunter

See what is filling your drives on Windows, as a map or a treemap. Find big files and duplicates, and clean up.

Written in [Blood](https://github.com/anomalyco/blood).

![A scanned folder as a map](docs/map.png)

![The same folder as a treemap](docs/treemap.png)

## Try the preview

1. Download `spacehunter.exe` from [Releases](../../releases).
2. Start it. There is nothing to install.
3. Click a drive, then **Scan**.

The app is not signed, so Windows may warn you the first time.

**This is a preview.** It can move files to the Recycle Bin and delete them permanently. It asks first, but check the list before you say yes. These parts have had little or no testing: the file dialogs, emptying the Recycle Bin, and dropping a folder on the window.

Run as administrator for faster scans of whole NTFS drives: it then reads the drive's index directly.

## Build it yourself

You need Blood 0.0.30 and clang.

```
cd blood
blood build --release -o spacehunter.exe
blood test
```
