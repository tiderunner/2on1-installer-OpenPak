<p align="center">
  <img src="docs/cover.png" alt="OpenPak HOME">
</p>

<p align="center">
  <img src="icon.jpg" width="72" alt="OpenPak HOME">
</p>

<p align="center">
  <a href="https://github.com/tiderunner/openpak-home/releases"><b>Download</b></a> ·
  <a href="RELEASE_NOTES.md">Patchnotes</a> ·
  <a href="README.en.md">English</a>
</p>

# OpenPak HOME

Homebrew-App, die ein HOME-Menü im Switch-2-Look direkt auf der Switch baut und
installiert, mit **OpenPak eShop** und **OpenPak Community** im HOME-Menü, dazu dem Stern für **OpenPak Rewards** (Switch Patcher ab 0.6.0).

> Basiert auf [2on1 Installer](https://github.com/natsumecy/2on1-installer) von natsumecy (MIT). **Inoffizieller Fork**, von natsumecy weder betreut noch unterstützt.
> Kostenlos und quelloffen. Nicht verbunden mit natsumecy, OpenPak oder Nintendo. Nutzung auf eigene Gefahr.

## Vorher / Nachher

Screenshots von der Konsole, Spiele und Profilbild unkenntlich gemacht.

**1. Switch-Design:** das gewohnte HOME-Menü, mit OpenPak

<img src="docs/home-stock.jpg" width="640" alt="1. Switch-Design">

**2. Neues Design:** der Look der Switch 2, mit den Original-Icons

<img src="docs/home-new.jpg" width="640" alt="2">

**3. Neues Design + OpenPak:** OpenPak eShop, Community und Rewards

<img src="docs/home-new-openpak.jpg" width="640" alt="3">

## Der Installer

Am PC gerendert, keine Fotos.

<img src="docs/screens/de-main.png" width="420" alt="Hauptmenü">
<img src="docs/screens/de-install.png" width="420" alt="Auswahl">
<img src="docs/screens/de-backups.png" width="420" alt="Backups">

## Voraussetzungen

- Switch mit Atmosphère, Firmware **22.5.0, 23.0.1, 23.5.0 oder 23.6.0**
- [OpenPak Switch Patcher](https://github.com/openpak/switch-patcher), auf **OpenPak** umgeschaltet

## Installation

1. Im OpenPak Switch Patcher **OpenPak** auswählen.
2. `openpak-home.nro` aus den [Releases](https://github.com/tiderunner/openpak-home/releases)
   nach `sdmc:/switch/OpenPak-Home/` kopieren.
3. Im Homebrew-Menü starten, **Design installieren** wählen und **HOME-Menü** angehakt lassen.
4. Neu starten.

Zum Entfernen in der App **Design entfernen** wählen und neu starten.

## Updates und Sprache

- **Nach Update suchen** im Hauptmenü lädt die neueste Version direkt auf der Switch. Beim Start fragt die App GitHub nach einer neuen Version und zeigt dann einen Punkt an.
- Der Schalter **OpenPak-Icons** unter „Installieren“ wählt zwischen OpenPak- und Original-Icons.
- Nach einem Firmware-Update warnt die App, wenn OpenPak HOME neu installiert werden muss. Startet das HOME-Menü gar nicht mehr, hilft nur, den Ordner auf der SD-Karte zu löschen (siehe unten).
- **Ultrahand ist optional** (Schalter **Ultrahand-Menü**, standardmäßig aus): Paket **OpenPak HOME** mit OpenPak HOME aus/an, Icons, Backups löschen, Info und Update.
- Die App gibt es auf Deutsch, Englisch, Chinesisch und Japanisch. Sie folgt der Sprache der Konsole, mit **−** wählst du selbst.
- Zeigt sie **Neu installieren**, hat sich OpenPak seit der letzten Installation geändert.
- Vor einem Update zeigt die App, was neu ist.
- Bei Problemen: **Y** (Info), dann **X** speichert `sdmc:/switch/OpenPak-Home/report.txt`. Häng die Datei an deine Meldung an.

## So funktioniert es

- Die App baut OpenPak HOME aus den Systemdateien deiner Konsole. Die Systemdateien selbst bleiben
  unverändert, alles landet auf der SD-Karte in `atmosphere/contents`.
- Vor jeder Installation legt sie ein Backup der ersetzten Dateien in `sdmc:/switch/OpenPak-Home/` an. Unter **Backups verwalten** lädst du sie (**A**), löschst eines (**X**) oder alle (**Y**). Mit **−** behält sie nur die neuesten 5.
- Die OpenPak-Symbole liest sie aus `atmosphere/config/openpak/qlaunch_brand.bin`, also aus deiner
  eigenen OpenPak-Installation, samt der Farben. Im Repo liegen weder Code noch Grafikdateien von OpenPak.

## Rettungsmenü (Test)

Ist hekate auf der SD-Karte, legt die App den Boot-Eintrag **OpenPak HOME Rettung** an (unter **More Configs**).
Die aktuelle Version zeigt nur das Menü und ändert nichts. Mehr unter [rescue/](rescue/README.md).

## Gut zu wissen

- Vorher ein NAND-Backup machen, am besten im emuMMC nutzen.
- Nicht mit NXThemes Installer oder anderen Themes mischen.
- Die OpenPak-Benachrichtigung (Overlay) ist nicht angepasst.
- Zurück auf Nintendo? OpenPak HOME neu installieren, sonst bleiben die OpenPak-Symbole.
- **Konsole startet nicht?** Auf der SD-Karte den Ordner `atmosphere/contents/0100000000001000` löschen.

## Credits und Lizenz

- **2on1 UI und 2on1 Installer (Grundlage dieses Forks):** [natsumecy](https://github.com/natsumecy), MIT-Lizenz (siehe [LICENSE](LICENSE))
- **OpenPak:** [OpenPak-Projekt](https://github.com/openpak). Name und Logo gehören dem Projekt.
- Dank des Originals an 761699368 (tekqart) und haydn213 fürs Testen.
- Bibliotheken: FreeType (Portions of this software are copyright © 2026 The FreeType Project,
  [Lizenz](source/third_party/freetype/FTL.TXT)), texture2ddecoder (MIT),
  stb_truetype (public domain), [Zstandard](source/third_party/zstd/LICENSE) (BSD), Pillow-Resampling (HPND)
