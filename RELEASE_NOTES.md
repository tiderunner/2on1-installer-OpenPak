# OpenPak HOME 1.11.0

- **Rettungsmenü für hekate (Test):** Die App legt beim Start selbst den Boot-Eintrag **OpenPak HOME Rettung** an (in hekate unter **More Configs**)
- Bedienung per Touch oder mit Lautstärke und Power
- **Es ändert noch nichts:** Das Abschalten des Designs folgt

## 1.10.0

- **Neuer Ordner:** App, Backups und Einstellungen liegen jetzt in `sdmc:/switch/OpenPak-Home`. Der alte Ordner zieht beim ersten Start um

## 1.9.0

- **Neuer Name:** Der Fork heißt jetzt **OpenPak HOME** und hat ein eigenes Icon (basiert auf 2on1 Installer, MIT)
- Die App-Datei heißt jetzt `openpak-home.nro`
- Das Ultrahand-Menü heißt ebenfalls **OpenPak HOME** und wird beim Start umgestellt
- Backups und Einstellungen bleiben, wo sie sind
- Projektseite: Urheber und Lizenzen richtig genannt
- **Von 1.8.0 oder älter:** Das Update in der App klappt nicht. Kopiere `openpak-home.nro` einmal selbst auf die SD-Karte

## 1.8.0

- **Ultrahand:** zeigt die aktive Auswahl (2on1 an/aus, Icons)
- **Ultrahand:** Backups einzeln oder alle löschen (**A** halten)
- **Ultrahand:** neue Info-Seite mit 2on1-Version und Firmware
- **Ultrahand:** Das Menü wird nach einem App-Update beim Start erneuert
- Status **Ausgeschaltet**, wenn 2on1 in Ultrahand aus ist
- Unter **Backups verwalten** mit **−**: nur die neuesten 5 behalten
- Vor dem Update zeigt die App, was neu ist
- Fehlerbericht speichern: unter **Info** mit **X**

## 1.7.0

- **Backups verwalten** (bisher „Backup laden“): mit **A** laden, mit **X** eines löschen, mit **Y** alle löschen
- Projektseite mit Bildern vom Installer
- Neue Vorher/Nachher-Bilder vom HOME-Menü auf der Projektseite

## 1.6.0

- **Firmware-Warnung:** Die App warnt beim Start, wenn 2on1 für eine ältere Systemversion gebaut wurde (dafür einmal mit 1.6.0 neu installieren)
- **Was ist neu?** Nach einem Update zeigt die App einmal die Neuerungen
- **Ultrahand** ist als optional gekennzeichnet

## 1.5.0

- **Ultrahand-Menü (optional):** Unter „Installieren“ den Schalter **Ultrahand-Menü** einschalten (standardmäßig aus, nur mit installiertem Ultrahand)
- **2on1 Einstellungen:** 2on1 aus- und einschalten
- **2on1 Icons:** Original- oder OpenPak-Icons
- **2on1 Update:** nach Update suchen und den Installer herunterladen
- **A halten** tauscht die Dateien und startet nach Hekate neu

## 1.4.0

- **Icon-Auswahl:** Unter „Installieren“ gibt es den Schalter **OpenPak-Icons**. Aus = die Original-Icons von eShop, Online und GameShare, das HOME-Menü bleibt 2on1
- **Update-Hinweis:** Die App prüft beim Start im Hintergrund auf eine neue Version und markiert dann **Nach Update suchen** mit einem Punkt

## 1.3.0

- **Deutsch:** Der Installer ist komplett übersetzt. Er folgt der Sprache der Konsole, mit **−** kannst du sie selbst wählen
- **Neu installieren:** Die App meldet, wenn sich OpenPak seit der letzten Installation geändert hat (gilt für Installationen ab 1.3.0)

## 1.2.0

- Neu im Hauptmenü: **Check for update** lädt die neueste Version direkt auf der Switch und startet neu
- Kein Kopieren am PC mehr nötig (ab dieser Version)

## 1.1.0

- **OpenPak Rewards:** Der GameShare-Button zeigt jetzt den goldenen Stern von OpenPak
- Stern und Farbe kommen aus deiner OpenPak-Installation (Switch Patcher ab 0.6.0, danach 2on1 neu installieren)

## 1.0.0

Erste Version mit eigener Versionsnummer. Inoffizieller Fork von
[natsumecy/2on1-installer](https://github.com/natsumecy/2on1-installer) 0.3.3. Kostenlos, MIT-Lizenz.

## Neu gegenüber dem Original

- OpenPak eShop und OpenPak Community im 2on1-HOME-Menü, mit den Icons aus deiner OpenPak-Installation
- Die Button-Farben werden aus der OpenPak-Branding-Datei gelesen
- Neuere Versionen der Branding-Datei werden akzeptiert, solange neue Felder nur angehängt werden
- Danke an [tobagin](https://github.com/tobagin) für den Pull Request

## Installation

1. Im OpenPak Switch Patcher **OpenPak** auswählen.
2. `2on1-installer.nro` nach `sdmc:/switch/2on1/` kopieren und im Homebrew-Menü starten.
3. 2on1 UI mit **HOME-Menü** installieren und neu starten.

Update von einem früheren Build: NRO ersetzen und 2on1 neu installieren.

## Gut zu wissen

- Vorher ein NAND-Backup machen, am besten im emuMMC nutzen.
- Firmware: 22.5.0, 23.0.1, 23.5.0, 23.6.0
- Die OpenPak-Benachrichtigung (Overlay) ist nicht angepasst.
- Zurück auf Nintendo? 2on1 neu installieren, sonst bleiben die OpenPak-Icons.
- Startet die Konsole nicht: `atmosphere/contents/0100000000001000` auf der SD-Karte löschen.
