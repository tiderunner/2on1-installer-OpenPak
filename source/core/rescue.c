#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "rescue.h"

#define PAYLOAD "bootloader/payloads/openpak-home-rescue.bin"
#define ICON "bootloader/res/openpak_home_nobox.bmp"
#define ENTRY "bootloader/ini/openpak-home.ini"

static const char ENTRY_TEXT[] = "[OpenPak HOME Rettung]\npayload=" PAYLOAD "\nicon=" ICON "\n";

static char *read_all(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    char *buf = NULL;
    long n = fseek(f, 0, SEEK_END) ? -1 : ftell(f);
    if (n > 0 && n <= 4 << 20 && !fseek(f, 0, SEEK_SET) && (buf = malloc(n)) && fread(buf, 1, n, f) != (size_t)n) {
        free(buf);
        buf = NULL;
    }
    fclose(f);
    *len = buf ? (size_t)n : 0;
    return buf;
}

// Write data to <root>/<rel> through a temporary file, unless it is already there.
static bool put(const char *root, const char *rel, const char *data, size_t len) {
    char path[512], tmp[520], dir[512];
    size_t have_len;
    snprintf(path, sizeof path, "%s/%s", root, rel);
    char *have = read_all(path, &have_len);
    bool same = have && have_len == len && !memcmp(have, data, len);
    free(have);
    if (same) return true;
    snprintf(dir, sizeof dir, "%s", path);
    *strrchr(dir, '/') = 0;
    mkdir(dir, 0777);
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    FILE *f = fopen(tmp, "wb");
    if (!f) return false;
    bool ok = fwrite(data, 1, len, f) == len;
    ok = !fclose(f) && ok;
    if (ok) {
        remove(path);                                    // the SD card cannot rename over a file
        ok = !rename(tmp, path);
    }
    if (!ok) remove(tmp);
    return ok;
}

static bool put_from(const char *root, const char *rel, const char *rom, const char *name) {
    char src[512];
    size_t len;
    snprintf(src, sizeof src, "%s/%s", rom, name);
    char *data = read_all(src, &len);
    bool ok = data && put(root, rel, data, len);
    free(data);
    return ok;
}

void rescue_install(const char *root, const char *rom) {
    char path[512];
    struct stat st;
    snprintf(path, sizeof path, "%s/bootloader", root);
    if (stat(path, &st) || !S_ISDIR(st.st_mode)) return;  // no hekate on this card
    if (!put_from(root, PAYLOAD, rom, "openpak-home-rescue.bin")) return;  // no entry without its payload
    put_from(root, ICON, rom, "openpak_home_nobox.bmp");
    put(root, ENTRY, ENTRY_TEXT, sizeof ENTRY_TEXT - 1);
}
