# OpenPak HOME Rettung (Testversion)

Ein eigener Payload für den Fall, dass das HOME-Menü nach einem Firmware-Update nicht mehr startet.
**Diese Testversion zeigt nur das Menü und verändert nichts auf der SD-Karte.**

![Menü](../docs/rescue.png)

## Testen

Die App legt beim Start alles selbst an (wenn es den Ordner `bootloader` gibt):

- `bootloader/payloads/openpak-home-rescue.bin`
- `bootloader/ini/openpak-home.ini` (Boot-Eintrag)
- `bootloader/res/openpak_home_nobox.bmp` (Symbol)

In hekate dann **Launch → More Configs → OpenPak HOME Rettung**.

Bedienung: Kachel antippen, oder mit Lautstärke wählen und mit Power bestätigen.
Nach drei Minuten ohne Eingabe schaltet sich die Konsole aus. „Zurück zu hekate“ startet `atmosphere/reboot_payload.bin`, sonst `bootloader/update.bin`.

## Lizenz

Der Payload wird mit dem Quellcode von [hekate](https://github.com/CTCaer/hekate) (v6.5.6, naehrwert und CTCaer)
gebaut und steht wie dieser unter der GPL-2.0 (siehe [LICENSE](LICENSE)). Die App selbst bleibt unter MIT.
