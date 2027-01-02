# SpaceHunter

See what is filling your drives on Windows, as a map or a treemap. Find big files and duplicates, and clean up.

Built in [Blood](https://github.com/anomalyco/blood), a modern programming language, for maximum speed.

<p align="center">
  <a href="https://github.com/imzondax/SpaceHunter/releases/latest"><img src="https://img.shields.io/github/v/release/imzondax/SpaceHunter?label=version&color=5aa9ff" alt="Latest version"></a>
  <a href="https://github.com/imzondax/SpaceHunter/releases"><img src="https://img.shields.io/github/downloads/imzondax/SpaceHunter/total?label=downloads&color=39d6b5" alt="Downloads"></a>
</p>
<p align="center"><b><a href="https://imzondax.github.io/SpaceHunter/">Website</a> · <a href="https://imzondax.github.io/SpaceHunter/preview.html">See every screen</a> · <a href="https://github.com/imzondax/SpaceHunter/releases/latest">Download</a></b></p>

![The home screen with every drive and its free space](docs/images/home.webp)

![A scanned folder as a map](docs/images/map.webp)

![The same folder as a treemap](docs/images/treemap.webp)

## Install

1. Download the setup file from the [latest release](../../releases/latest) and run it. It installs for you only and needs no administrator rights.
2. Start SpaceHunter from the Start menu.
3. Click a drive, then **Scan**.

Rather not install? `spacehunter.exe` on the same page runs on its own.

The app is not signed, so Windows may warn you the first time.

It can move files to the Recycle Bin and delete them permanently. It asks first, but check the list before you say yes. These parts have had little or no testing: the file dialogs, emptying the Recycle Bin, and dropping a folder on the window.

## Speed

| What | Time |
|---|---|
| Scan a C: drive, 3.2 million files and folders | 8.0 s |
| Search all 3.2 million names | 11 ms |
| List likely duplicates over 1 MB | 14 ms |
| Scan C:\Windows, 420,000 files and folders | 2.9 s (robocopy /L 13.2 s, dir /s 29.9 s) |

Version 0.1.0, Ryzen 7 9800X3D, NVMe SSD, files already in Windows' cache. [More numbers and how they were measured](https://imzondax.github.io/SpaceHunter/#speed).

## Good to know

SpaceHunter checks this page for a newer version at every start, and asks before it updates.

Duplicate hunts list files with the same name and size in a moment. Before a copy is deleted from that list, its content is compared with the copies that stay. Files up to 16 MB are compared in full, bigger ones at 16 spots, so a small difference can be missed: tick **Compare every byte** in the delete window for anything you can't replace. **Compare all contents (slow)** also finds renamed copies, but can take hours on a big hard disk. Finished work is saved, so you can stop and go on later.

Run as administrator for faster scans of whole NTFS drives: it then reads the drive's index directly.

## Build it yourself

You need Blood 0.0.30 and clang.

```
cd blood
blood build --release -o spacehunter.exe
blood test
```

For the installer, install [Inno Setup 6](https://jrsoftware.org/isinfo.php) and run `ISCC installer.iss` in `blood`.
