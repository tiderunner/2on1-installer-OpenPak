// Self-update from the fork's newest published GitHub release.
#pragma once
#include <stdbool.h>
#include <stddef.h>

typedef void (*UpdateProgress)(int percent);

// 1: a newer version than current exists (its tag in tag), 0: up to date, -1: failed (err).
int update_check(const char *current, char *tag, size_t tagn, char *err, size_t errn);
// The release notes of tag ("de" or "en") as plain text; false if the release has none.
bool update_notes(const char *tag, const char *lang, char *out, size_t n);
// Downloads the NRO of release tag to path. Only a complete NRO is left there.
bool update_download(const char *tag, const char *path, UpdateProgress progress, char *err, size_t errn);
