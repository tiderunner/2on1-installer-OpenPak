// The rescue payload and its hekate boot entry ("More Configs").
#pragma once
#include <stdbool.h>

// Put payload, icon and boot entry from <rom> onto the card at <root>, if hekate is there.
// Only files that differ are written. Nothing else in bootloader/ is touched.
void rescue_install(const char *root, const char *rom);
