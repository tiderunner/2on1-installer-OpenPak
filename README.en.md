<p align="center">
  <img src="docs/cover.png" alt="OpenPak HOME">
</p>

<p align="center">
  <img src="icon.jpg" width="72" alt="OpenPak HOME">
</p>

<p align="center">
  <a href="https://github.com/tiderunner/openpak-home/releases"><b>Download</b></a> ·
  <a href="RELEASE_NOTES.en.md">Release notes</a> ·
  <a href="README.md">Deutsch</a>
</p>

# OpenPak HOME

Homebrew app that builds and installs a Switch 2 style HOME menu directly on the
Switch, with **OpenPak eShop** and **OpenPak Community** in the HOME menu, plus the **OpenPak Rewards** star (Switch Patcher 0.6.0 or newer).

> Based on [2on1 Installer](https://github.com/natsumecy/2on1-installer) by natsumecy (MIT). **Unofficial fork**, not maintained or supported by natsumecy.
> Free and open source. Not affiliated with natsumecy, OpenPak or Nintendo. Use at your own risk.

## Before / after

Screenshots from the console (German system language), games and profile picture blurred.

**1. Switch design:** the usual HOME Menu, with OpenPak

<img src="docs/home-stock.jpg" width="640" alt="1. Switch design">

**2. New design:** the Switch 2 look, with the stock icons

<img src="docs/home-new.jpg" width="640" alt="2">

**3. New design + OpenPak:** OpenPak eShop, Community and Rewards

<img src="docs/home-new-openpak.jpg" width="640" alt="3">

## The installer

Rendered on a PC, not photos.

<img src="docs/screens/en-main.png" width="420" alt="Main menu">
<img src="docs/screens/en-install.png" width="420" alt="Install choice">
<img src="docs/screens/en-backups.png" width="420" alt="Backups">

## Requirements

- Switch with Atmosphère, firmware **22.5.0, 23.0.1, 23.5.0 or 23.6.0**
- [OpenPak Switch Patcher](https://github.com/openpak/switch-patcher), switched to **OpenPak**

## Installation

1. Select **OpenPak** in the OpenPak Switch Patcher.
2. Copy `openpak-home.nro` from the [releases](https://github.com/tiderunner/openpak-home/releases)
   to `sdmc:/switch/OpenPak-Home/`.
3. Start it from the homebrew menu, choose **Install design** and keep **HOME menu** checked.
4. Reboot.

To remove it, choose **Remove design** in the app and reboot.

## Updates and language

- **Check for update** in the main menu downloads the newest version on the Switch. At start the app asks GitHub for a newer version and shows a dot.
- The **OpenPak icons** switch on the Install screen chooses between OpenPak and stock icons.
- After a firmware update the app warns when OpenPak HOME has to be installed again. If HOME no longer starts at all, delete the folder on the SD card.
- **Ultrahand is optional** (**Ultrahand menu** switch, off by default): the **OpenPak HOME** package with OpenPak HOME off/on, icons, backup deletion, info and update.
- The app speaks English, German, Chinese and Japanese. It follows the console language, or press **−** to choose.
- If it shows **Reinstall needed**, OpenPak has changed since the last install.
- Before an update the app shows what is new.
- Problems: **Y** (About), then **X** saves `sdmc:/switch/OpenPak-Home/report.txt`. Attach that file to your report.

## How it works

- The app builds OpenPak HOME from your console's system files. The system files stay unchanged,
  everything goes to `atmosphere/contents` on the SD card.
- Before each installation it backs up the replaced files to `sdmc:/switch/`. **Manage backups** restores them (**A**), deletes one (**X**) or all (**Y**). With **−** only the newest 5 are kept.
- The OpenPak icons and colours are read from `atmosphere/config/openpak/qlaunch_brand.bin`, i.e. from
  your own OpenPak installation. The repo contains no OpenPak code or artwork files.

## Rescue menu (test)

If hekate is on the SD card, the app creates the boot entry **OpenPak HOME Rettung** (under **More Configs**).
The current version only shows its menu and changes nothing. More in [rescue/](rescue/README.en.md).

## Good to know

- Make a NAND backup first, ideally use emuMMC.
- Do not mix with NXThemes Installer or other themes.
- The OpenPak notification (overlay) is not adapted.
- Switching back to Nintendo? Install OpenPak HOME again, otherwise the OpenPak icons stay.
- **Console does not boot?** Delete `atmosphere/contents/0100000000001000` on the SD card.

## Credits and license

- **2on1 UI and 2on1 Installer (the base of this fork):** [natsumecy](https://github.com/natsumecy), MIT license (see [LICENSE](LICENSE))
- **OpenPak:** [OpenPak project](https://github.com/openpak). Name and logo belong to the project.
- The original thanks 761699368 (tekqart) and haydn213 for testing.
- Libraries: FreeType (Portions of this software are copyright © 2026 The FreeType Project,
  [license](source/third_party/freetype/FTL.TXT)), texture2ddecoder (MIT),
  stb_truetype (public domain), [Zstandard](source/third_party/zstd/LICENSE) (BSD), Pillow resampling (HPND)
