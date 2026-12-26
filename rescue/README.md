# OpenPak HOME Rettung (Testversion)

Ein eigener Payload für den Fall, dass das HOME-Menü nach einem Firmware-Update nicht mehr startet.
**Diese Testversion zeigt nur das Menü und verändert nichts auf der SD-Karte.**

![Menü](../docs/rescue.png)

## Testen

1. Auf GitHub unter **Actions → Rettungs-Payload bauen** beim neuesten Lauf das Artefakt `openpak-home-rescue` laden und entpacken.
2. `openpak-home-rescue.bin` nach `sdmc:/bootloader/payloads/` kopieren.
3. In hekate **Payloads → openpak-home-rescue.bin** starten.

Bedienung: Lautstärke wählt, Power bestätigt. Nach drei Minuten ohne Taste schaltet sich die Konsole aus.
„Zurück zu hekate“ startet `bootloader/update.bin`.

## Lizenz

Der Payload wird mit dem Quellcode von [hekate](https://github.com/CTCaer/hekate) (v6.5.6, naehrwert und CTCaer)
gebaut und steht wie dieser unter der GPL-2.0 (siehe [LICENSE](LICENSE)). Die App selbst bleibt unter MIT.
