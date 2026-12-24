<p align="center">
  <img src="docs/cover-openpak.png" alt="2on1 UI mit OpenPak">
</p>

<p align="center">
  <img src="icon.jpg" width="72" alt="2on1">
  &nbsp;&nbsp;<b>+</b>&nbsp;&nbsp;
  <img src="https://raw.githubusercontent.com/openpak/.github/main/profile/brand/openpak-icon-512.png" width="72" alt="OpenPak">
</p>

<p align="center">
  <a href="https://github.com/tiderunner/2on1-installer-OpenPak/releases"><b>Download</b></a> ·
  <a href="RELEASE_NOTES.md">Patchnotes</a> ·
  <a href="README.en.md">English</a>
</p>

# 2on1 Installer OpenPak

Homebrew-App, die [2on1 UI](https://github.com/natsumecy/2on1-ui) direkt auf der Switch baut und
installiert, mit **OpenPak eShop** und **OpenPak Community** im HOME-Menü, dazu dem Stern für **OpenPak Rewards** (Switch Patcher ab 0.6.0).

> **Inoffizieller Fork** von [natsumecy/2on1-installer](https://github.com/natsumecy/2on1-installer).
> Kostenlos und quelloffen. Nicht verbunden mit natsumecy, OpenPak oder Nintendo. Nutzung auf eigene Gefahr.

## Vorher / Nachher

Screenshots von der Konsole, Spiele und Profilbild unkenntlich gemacht.

**1. Switch-Design:** das gewohnte HOME-Menü, mit OpenPak

<img src="docs/home-stock.jpg" width="640" alt="1. Switch-Design">

**2. 2on1:** der Look der Switch 2, mit den Original-Icons

<img src="docs/home-2on1.jpg" width="640" alt="2. 2on1">

**3. 2on1 + OpenPak:** OpenPak eShop, Community und Rewards

<img src="docs/home-2on1-openpak.jpg" width="640" alt="3. 2on1 + OpenPak">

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
2. `2on1-installer.nro` aus den [Releases](https://github.com/tiderunner/2on1-installer-OpenPak/releases)
   nach `sdmc:/switch/2on1/` kopieren.
3. Im Homebrew-Menü starten, **2on1 UI installieren** wählen und **HOME-Menü** angehakt lassen.
4. Neu starten.

Zum Entfernen in der App **2on1 entfernen** wählen und neu starten.

## Updates und Sprache

- **Nach Update suchen** im Hauptmenü lädt die neueste Version direkt auf der Switch. Beim Start fragt die App GitHub nach einer neuen Version und zeigt dann einen Punkt an.
- Der Schalter **OpenPak-Icons** unter „Installieren“ wählt zwischen OpenPak- und Original-Icons.
- Nach einem Firmware-Update warnt die App, wenn 2on1 neu installiert werden muss. Startet das HOME-Menü gar nicht mehr, hilft nur, den Ordner auf der SD-Karte zu löschen (siehe unten).
- **Ultrahand ist optional** (Schalter **Ultrahand-Menü**, standardmäßig aus): Paket **2on1 UI** mit 2on1 aus/an, Icons, Backups löschen, Info und Update.
- Die App gibt es auf Deutsch, Englisch, Chinesisch und Japanisch. Sie folgt der Sprache der Konsole, mit **−** wählst du selbst.
- Zeigt sie **Neu installieren**, hat sich OpenPak seit der letzten Installation geändert.
- Vor einem Update zeigt die App, was neu ist.
- Bei Problemen: **Y** (Info), dann **X** speichert `sdmc:/switch/2on1/report.txt`. Häng die Datei an deine Meldung an.

## So funktioniert es

- Die App baut 2on1 UI aus den Systemdateien deiner Konsole. Die Systemdateien selbst bleiben
  unverändert, alles landet auf der SD-Karte in `atmosphere/contents`.
- Vor jeder Installation legt sie ein Backup der ersetzten Dateien in `sdmc:/switch/2on1/` an. Unter **Backups verwalten** lädst du sie (**A**), löschst eines (**X**) oder alle (**Y**). Mit **−** behält sie nur die neuesten 5.
- Die OpenPak-Symbole liest sie aus `atmosphere/config/openpak/qlaunch_brand.bin`, also aus deiner
  eigenen OpenPak-Installation, samt der Farben. Im Repo liegen weder Code noch Grafikdateien von OpenPak.

## Gut zu wissen

- Vorher ein NAND-Backup machen, am besten im emuMMC nutzen.
- Nicht mit NXThemes Installer oder anderen Themes mischen.
- Die OpenPak-Benachrichtigung (Overlay) ist nicht angepasst.
- Zurück auf Nintendo? 2on1 neu installieren, sonst bleiben die OpenPak-Symbole.
- **Konsole startet nicht?** Auf der SD-Karte den Ordner `atmosphere/contents/0100000000001000` löschen.

## Credits und Lizenz

- **2on1 UI und Installer:** [natsumecy](https://github.com/natsumecy), MIT-Lizenz (siehe [LICENSE](LICENSE))
- **OpenPak:** [OpenPak-Projekt](https://github.com/openpak). Name und Logo gehören dem Projekt.
- Dank des Originals an 761699368 (tekqart) und haydn213 fürs Testen.
- Bibliotheken: FreeType (Portions of this software are copyright © 2026 The FreeType Project,
  [Lizenz](source/third_party/freetype/FTL.TXT)), texture2ddecoder (MIT),
  stb_truetype (public domain), Pillow-Resampling (HPND)
