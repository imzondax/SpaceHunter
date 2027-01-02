# SpaceHunter – Disk Space Analyzer for Windows

SpaceHunter is a free disk space analyzer for Windows 10 and 11 that shows what is filling your drives, finds large files and duplicates, and helps you free up space.

<p align="center">
  <a href="https://github.com/imzondax/SpaceHunter/releases/latest"><img src="https://img.shields.io/github/v/release/imzondax/SpaceHunter?label=version&color=5aa9ff" alt="Latest version"></a>
  <a href="https://github.com/imzondax/SpaceHunter/releases"><img src="https://img.shields.io/github/downloads/imzondax/SpaceHunter/total?label=downloads&color=39d6b5" alt="Downloads"></a>
</p>

![SpaceHunter showing a scanned folder: a list of folder sizes, and a map with each folder as a circle sized by the space it uses](docs/images/map.webp)

<p align="center"><b><a href="https://github.com/imzondax/SpaceHunter/releases/latest">Download SpaceHunter for Windows</a> · <a href="https://imzondax.github.io/SpaceHunter/">SpaceHunter website</a> · <a href="https://imzondax.github.io/SpaceHunter/preview.html">Screenshots of every screen</a></b></p>

## Features

- **See the big folders at once.** A map shows folders as circles, and a treemap shows large files as tiles coloured by type.
- **Find large and old files.** Search by name, size, type and age, with regular expressions if you want.
- **Remove duplicates with care.** A copy is compared with the one that stays before it is deleted.
- **Clean up leftovers.** Temporary files, browser caches, crash dumps and developer caches (npm, pip, yarn, cargo) untouched for a week go to the Recycle Bin.
- **See what grew.** Compare a scan with an earlier snapshot.
- **Export.** Save a scan as CSV, JSON or an HTML report.
- **Share screenshots safely.** "Hide names" masks file and folder names.

![Treemap of disk usage in SpaceHunter, with videos, games and archives in different colours](docs/images/treemap.webp)

## Quick start

1. Download the setup file from the [latest release](https://github.com/imzondax/SpaceHunter/releases/latest) and run it. It installs for you only and needs no administrator rights.
2. Start SpaceHunter from the Start menu.
3. Click a drive, then **Scan**.

Rather not install? `spacehunter.exe` on the same page runs on its own.

The app is not signed, so Windows may warn you the first time.

**Before you delete:** SpaceHunter can move files to the Recycle Bin and delete them permanently. Check the list before you say yes. The file dialogs, emptying the Recycle Bin, and dropping a folder on the window have had little testing.

## Command line

With `--path` SpaceHunter prints a report instead of opening a window. Run these in the folder with `spacehunter.exe`:

```powershell
# The 20 largest files and folders
.\spacehunter.exe --path C:\Users

# Export folder sizes to CSV (also .json, .html and .txt)
.\spacehunter.exe --path C:\Users -o folders.csv

# Videos over 1 GB, not changed for a year
.\spacehunter.exe --path C:\Users --find "\.mp4$" --min-size 1GB --older-than 365

# Save a snapshot, and see later what grew
.\spacehunter.exe --path C:\Users --save before.shs
.\spacehunter.exe --path C:\Users --diff before.shs

# Find duplicates by comparing contents
.\spacehunter.exe --path C:\Users --dupes --dupes-min 10MB
```

`--exclude node_modules` skips folders or files, `--include "*.mp4"` counts only some, and `--help` lists everything.

## Settings

Settings in the app cover hidden files, automatic snapshots and how many to keep, the NTFS index, hiding names, animations and updates. Settings, snapshots and saved duplicate work are kept in `%APPDATA%\SpaceHunter`, and stay there if you uninstall.

## Requirements

- 64-bit Windows 10 or 11
- Administrator rights are optional. With them, SpaceHunter can read the index of an NTFS drive directly instead of listing every folder.

## Speed

| What | Time |
|---|---|
| Scan a C: drive, 3.2 million files and folders | 8.0 s |
| Search all 3.2 million names | 11 ms |
| List likely duplicates over 1 MB | 14 ms |
| Scan C:\Windows, 420,000 files and folders | 2.9 s (robocopy /L 13.2 s, dir /s 29.9 s) |

Version 0.1.0, Ryzen 7 9800X3D, NVMe SSD, files already in Windows' cache. [How it was measured, and how to repeat the scan test](https://imzondax.github.io/SpaceHunter/#speed).

## FAQ

**What is taking up space on my C drive?**
Scan C: and open the map. The biggest circle is the biggest folder; double-click it to look inside.

**How do I find large files in Windows 11?**
Scan the drive and open **Files**. The largest files are at the top.

**Is it safe to delete duplicate files?**
SpaceHunter always keeps one copy. Files up to 16 MB are compared in full, bigger ones at 16 spots, so a small difference can be missed. Tick **Compare every byte** for anything you can't replace.

**Why didn't it find a renamed copy?**
The quick hunt lists files with the same name and size. **Compare all contents (slow)** also finds renamed copies, but can take hours on a big hard disk. Finished work is saved, so you can stop and go on later.

**Does it send my file names anywhere?**
No. SpaceHunter only contacts GitHub, to check for a newer version when it starts. It asks before it updates.

## Build it yourself

You need [Blood](https://github.com/anomalyco/blood) 0.0.30 and clang.

```
cd blood
blood build --release -o spacehunter.exe
blood test
```

For the installer, install [Inno Setup 6](https://jrsoftware.org/isinfo.php) and run `ISCC installer.iss` in `blood`.

## Contributing

Bug reports and ideas are welcome. See [CONTRIBUTING.md](CONTRIBUTING.md), and [SECURITY.md](SECURITY.md) for security problems.

## License

No license has been chosen yet.

---

Built by **ZNDX Software**
