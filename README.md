# SpaceHunter

See what is filling your drives on Windows, as a map or a treemap. Find big files and duplicates, and clean up.

Written in [Blood](https://github.com/anomalyco/blood).

![A scanned folder as a map](docs/map.png)

![The same folder as a treemap](docs/treemap.png)

## Try the preview

1. Download the setup file from [Releases](../../releases) and run it. It installs for you only and needs no administrator rights.
2. Start SpaceHunter from the Start menu.
3. Click a drive, then **Scan**.

Rather not install? `spacehunter.exe` on the same page runs on its own.

The app is not signed, so Windows may warn you the first time.

**This is a preview.** It can move files to the Recycle Bin and delete them permanently. It asks first, but check the list before you say yes. These parts have had little or no testing: the file dialogs, emptying the Recycle Bin, and dropping a folder on the window.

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
