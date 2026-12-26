# OpenPak HOME rescue (test version)

A payload of its own for the case that the HOME menu no longer starts after a firmware update.
**This test version only shows its menu and changes nothing on the SD card.**

![Menu](../docs/rescue.png)

## Testing

On start the app puts everything in place itself (if there is a `bootloader` folder):

- `bootloader/payloads/openpak-home-rescue.bin`
- `bootloader/ini/openpak-home.ini` (boot entry)
- `bootloader/res/openpak_home_nobox.bmp` (icon)

Then in hekate: **Launch → More Configs → OpenPak HOME Rettung**.

Controls: tap a card, or select with volume and confirm with power.
The console powers off after three minutes without input. "Back to hekate" starts `atmosphere/reboot_payload.bin`, or else `bootloader/update.bin`.

## Licence

The payload is built with the source of [hekate](https://github.com/CTCaer/hekate) (v6.5.6, naehrwert and CTCaer)
and is under the GPL-2.0 like it (see [LICENSE](LICENSE)). The app itself stays under MIT.
