; SpaceHunter, ZNDX Software
; Build spacehunter.exe first, then: ISCC installer.iss
; The same as VERSION in update.blood
#define Preview "0.1.0"

[Setup]
; Never change this: it is how an update finds the installed program.
AppId=no.kgtech.spacehunter
AppName=SpaceHunter
AppVersion={#Preview}
AppPublisher=ZNDX Software
AppPublisherURL=https://github.com/imzondax/SpaceHunter
VersionInfoVersion=0.1.0.10
; Per user, without administrator rights.
PrivilegesRequired=lowest
DefaultDirName={autopf}\SpaceHunter
DisableProgramGroupPage=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
OutputDir=target\installer
OutputBaseFilename=SpaceHunter-{#Preview}-setup
SetupIconFile=icon.ico
UninstallDisplayIcon={app}\spacehunter.exe
UninstallDisplayName=SpaceHunter
WizardStyle=modern
Compression=lzma2/max
SolidCompression=yes
CloseApplications=yes
RestartApplications=no

[Languages]
Name: "en"; MessagesFile: "compiler:Default.isl"
Name: "nb"; MessagesFile: "compiler:Languages\Norwegian.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; Flags: unchecked

; Settings and snapshots in %APPDATA%\SpaceHunter stay after an uninstall.
[Files]
Source: "spacehunter.exe"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\SpaceHunter"; Filename: "{app}\spacehunter.exe"
Name: "{autodesktop}\SpaceHunter"; Filename: "{app}\spacehunter.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\spacehunter.exe"; Description: "{cm:LaunchProgram,SpaceHunter}"; Flags: nowait postinstall skipifsilent
; SpaceHunter's own update installs silently and asks for this.
Filename: "{app}\spacehunter.exe"; Flags: nowait skipifnotsilent; Check: Reopen

[Code]
function Reopen: Boolean;
begin
  Result := ExpandConstant('{param:reopen|0}') = '1';
end;
