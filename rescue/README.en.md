# OpenPak HOME rescue (test version)

A payload of its own for the case that the HOME menu no longer starts after a firmware update.
**This test version only shows its menu and changes nothing on the SD card.**

![Menu](../docs/rescue.png)

## Testing

1. On GitHub under **Actions → Rettungs-Payload bauen**, download the `openpak-home-rescue` artifact of the latest run and unzip it.
2. Copy `openpak-home-rescue.bin` to `sdmc:/bootloader/payloads/`.
3. In hekate, start **Payloads → openpak-home-rescue.bin**.

Controls: volume selects, power confirms. The console powers off after three minutes without a button.
"Back to hekate" starts `bootloader/update.bin`.

## Licence

The payload is built with the source of [hekate](https://github.com/CTCaer/hekate) (v6.5.6, naehrwert and CTCaer)
and is under the GPL-2.0 like it (see [LICENSE](LICENSE)). The app itself stays under MIT.
