<p align="center">
  <img alt="Mips Launcher" src="program_info/mipslauncher-logo.png" width="160">
</p>

<h1 align="center">Mips Launcher</h1>

<p align="center">
  A pug-themed Minecraft launcher for Windows. Manage as many Minecraft instances as you like,
  each with its own mods, resource packs, worlds and settings.
</p>

## Features

- Pug everything: pixel-art pug instance icons, pug backgrounds and the crown-pug app icon
- Flat modern themes: **Mips Dark**, **Mips Light** and the pug-colored **Fawn**, **Black** and **Cream**
- Multiple isolated instances, mod loaders (Forge, NeoForge, Fabric, Quilt), Modrinth and CurseForge downloads
- Microsoft account sign-in, offline-friendly portable mode

## Download

Grab the latest build from the [Releases](../../releases) page:

- `MipsLauncher-Setup-<version>.exe` — installer
- `MipsLauncher-Windows-Portable-<version>.zip` — portable, unzip anywhere and run `mipslauncher.exe`

## Building on Windows

Requirements: Visual Studio 2022 Build Tools (C++), CMake, Ninja, Qt 6.8 (MSVC 2022 64-bit, with `qtimageformats` and `qtnetworkauth`), JDK 17.
Optional: [NSIS](https://nsis.sourceforge.io) for the installer.

```bat
git clone --recursive https://github.com/Sshanki/MipsLauncher.git
cd MipsLauncher
set QT_DIR=C:\Qt\6.8.3\msvc2022_64
scripts\package-windows.bat
```

The results land in `..\dist`. Pushing a `v*` tag makes GitHub Actions build both packages and attach them to a release.

## Credits and license

Mips Launcher is a fork of [Prism Launcher](https://github.com/PrismLauncher/PrismLauncher), itself a fork of
[MultiMC](https://github.com/MultiMC/Launcher). The launcher core, metadata servers and most of the code come from
those projects and their contributors. Licensed under **GPL-3.0** — see [LICENSE](LICENSE) and [COPYING.md](COPYING.md).

Background photo credits: [launcher/resources/backgrounds/CREDITS.md](launcher/resources/backgrounds/CREDITS.md).

Mips Launcher is not affiliated with or endorsed by Prism Launcher, MultiMC, Mojang or Microsoft.
