# Regeln für dieses Repo

- App und Daten liegen auf der SD-Karte in `sdmc:/switch/OpenPak-Home`. Für neue Versionen nie wieder `switch/2on1` und keine Dateien oder Namen mit „2on1“ verwenden (Nennung als Grundlage bleibt).
- Bei jedem Update Patchnotes schreiben: RELEASE_NOTES.md (Deutsch) und RELEASE_NOTES.en.md (Englisch).
- Versionen beginnen bei 1.0.0 und zählen aufwärts (APP_VERSION im Makefile, Tag vX.Y.Z).
- README.md (Deutsch) und README.en.md (Englisch) zusammen pflegen.
- Bei jeder neuen Version den Text `T_NEWS` in source/i18n.c („Was ist neu?“) in allen Sprachen anpassen.
