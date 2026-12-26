# OpenPak HOME 1.11.0

- **Rescue menu for hekate (test):** on start the app creates the boot entry **OpenPak HOME Rettung** (in hekate under **More Configs**)
- Works by touch or with the volume and power buttons
- **It changes nothing yet:** disabling the design will follow

## 1.10.0

- **New folder:** app, backups and settings are now in `sdmc:/switch/OpenPak-Home`. The old folder moves at first start

## 1.9.0

- **New name:** the fork is now called **OpenPak HOME** and has its own icon (based on 2on1 Installer, MIT)
- The app file is now `openpak-home.nro`
- The Ultrahand menu is renamed to **OpenPak HOME** too, at app start
- Backups and settings stay where they are
- Project page: authors and licences credited correctly
- **From 1.8.0 or older:** the in-app update does not work. Copy `openpak-home.nro` to the SD card yourself once

## 1.8.0

- **Ultrahand:** shows the active choice (2on1 on/off, icons)
- **Ultrahand:** delete single backups or all of them (hold **A**)
- **Ultrahand:** new info page with 2on1 version and firmware
- **Ultrahand:** the menu is refreshed at app start after an update
- Status **Switched off** when 2on1 is off in Ultrahand
- **Manage backups**, **−**: keep only the newest 5
- The app shows what is new before an update
- Save an error report: **About**, then **X**

## 1.7.0

- **Manage backups** (was "Restore a backup"): **A** restores, **X** deletes one, **Y** deletes all
- Project page with pictures of the installer
- New before/after pictures of the HOME Menu on the project page

## 1.6.0

- **Firmware warning:** the app warns at start when 2on1 was built for an older system version (install once again with 1.6.0 for this)
- **What's new:** after an update the app shows the changes once
- **Ultrahand** is marked as optional

## 1.5.0

- **Ultrahand menu (optional):** turn on **Ultrahand menu** on the **Install** screen (off by default, needs Ultrahand)
- **2on1 Settings:** turn 2on1 off and on
- **2on1 Icons:** stock or OpenPak icons
- **2on1 Update:** check for an update and download the installer
- **Hold A** swaps the files and restarts to hekate

## 1.4.0

- **Icon choice:** the **Install** screen has an **OpenPak icons** switch. Off = the stock eShop, Online and GameShare icons; the HOME Menu stays 2on1
- **Update notice:** the app checks for a newer version in the background at start and marks **Check for update** with a dot

## 1.3.0

- **German:** the installer is fully translated. It follows the console language, or press **−** to pick one
- **Reinstall hint:** the app tells you when OpenPak has changed since the last install (for installs made with 1.3.0 or later)

## 1.2.0

- New in the main menu: **Check for update** downloads the newest version on the Switch and restarts
- No more copying from a PC (from this version on)

## 1.1.0

- **OpenPak Rewards:** the GameShare button now shows OpenPak's gold star
- Star and colour come from your own OpenPak installation (Switch Patcher 0.6.0 or newer, then install 2on1 again)

## 1.0.0

First release with its own version number. Unofficial fork of
[natsumecy/2on1-installer](https://github.com/natsumecy/2on1-installer) 0.3.3. Free, MIT license.

## New compared to the original

- OpenPak eShop and OpenPak Community in the 2on1 HOME menu, using the icons from your OpenPak installation
- Button colours are read from the OpenPak branding file
- Newer branding file versions are accepted as long as new fields are only appended
- Thanks to [tobagin](https://github.com/tobagin) for the pull request

## Installation

1. Select **OpenPak** in the OpenPak Switch Patcher.
2. Copy `2on1-installer.nro` to `sdmc:/switch/2on1/` and start it from the homebrew menu.
3. Install 2on1 UI with **HOME menu** and reboot.

Updating from an earlier build: replace the NRO and install 2on1 again.

## Good to know

- Make a NAND backup first, ideally use emuMMC.
- Firmware: 22.5.0, 23.0.1, 23.5.0, 23.6.0
- The OpenPak notification (overlay) is not adapted.
- Switching back to Nintendo? Install 2on1 again, otherwise the OpenPak icons stay.
- Console does not boot: delete `atmosphere/contents/0100000000001000` on the SD card.
