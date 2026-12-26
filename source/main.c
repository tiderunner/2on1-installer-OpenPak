// 2on1 UI installer: builds 2on1 UI from this console's own system files
// and installs it (with a backup), restores or deletes a backup, or removes 2on1.
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <sys/stat.h>
#include <dirent.h>
#include <limits.h>
#include <unistd.h>
#include <switch.h>
#include "keys.h"
#include "nca.h"
#include "derive.h"
#include "ui.h"
#include "ui_nx.h"
#include <zlib.h>
#include "screens.h"
#include "i18n.h"
#include "audio.h"
#include "update.h"
#include "core/install.h"
#include "core/rescue.h"
#include "core/openpak.h"
#include "core/ns2.h"
#include "core/ns2art.h"
#include "core/ns2hud.h"

#define DATA "sdmc:/" DATA_DIR                // this app's folder (core/install.h)
#define NS2_DIR DATA "/ns2"

#define DATA_MIN 0x0100000000000800ULL
#define DATA_MAX 0x0100000000000FFFULL

static Keys g_keys;
static Pack g_pack;
static uint8_t *g_pack_data;
static NcmContentMetaDatabase g_db;
static NcmContentStorage g_cs;
static Romfs g_rom;
static u64 g_rom_tid;
static char g_fw[32], g_message[1024], g_backups[16][32], g_backup_fw[16][16];
static View g_v;
static Ns2Report g_ns2;
static ProInputs g_snd;                          // made when a Pro part is installed
static char (*g_stock)[160];                     // stock files of the whole_title() titles (core/install.h)
static uint32_t g_nstock;

static void sha1_fn(void *d, const void *s, size_t n) { sha1CalculateHash(d, s, n); }

// ---- reading stock files from the system NCAs ----
static bool open_title(u64 tid, const char **why) {
    if (tid == g_rom_tid) return true;
    if (g_rom_tid) romfs_close(&g_rom);
    g_rom_tid = 0;
    NcmContentMetaKey key;
    NcmContentId cid;
    if (R_FAILED(ncmContentMetaDatabaseGetLatestContentMetaKey(&g_db, &key, tid)) ||
        R_FAILED(ncmContentMetaDatabaseGetContentIdByType(&g_db, &cid, &key,
                 tid >= DATA_MIN && tid <= DATA_MAX ? NcmContentType_Data : NcmContentType_Program))) {
        *why = "system title not found"; return false;
    }
    if (R_FAILED(romfs_open(&g_rom, &g_cs, &cid, &g_keys, why))) return false;
    g_rom_tid = tid;
    return true;
}

static bool g_stock_failed;                      // a file of the title being listed was left out

static void add_stock(void *ctx, const char *path) {
    char full[160];
    char (*s)[160] = NULL;
    if (snprintf(full, sizeof full, "%016llX/romfs%s", (unsigned long long)*(const u64 *)ctx, path) >= (int)sizeof full ||
        !(s = realloc(g_stock, (g_nstock + 1) * sizeof *s))) { g_stock_failed = true; return; }
    g_stock = s;
    if (!pack_add_managed(&g_pack, full)) { g_stock_failed = true; return; }
    memcpy(g_stock[g_nstock++], full, sizeof full);
}

// Every stock file of the titles install_parts writes whole (whole_title), into g_stock and the
// pack's managed paths. A title that cannot be listed completely gets none, so install_parts refuses it.
static void list_stock(void) {
    g_stock = calloc(1, sizeof *g_stock);       // not NULL: install_parts writes titles whole
    uint32_t n = g_pack.nmanaged;
    for (uint32_t i = 0; i < n; i++) {
        u64 tid = strtoull(g_pack.managed[i], NULL, 16);
        bool seen = false;
        for (uint32_t k = 0; k < i && !seen; k++) seen = strtoull(g_pack.managed[k], NULL, 16) == tid;
        const char *why;
        if (seen || !whole_title(g_pack.managed[i]) || !open_title(tid, &why)) continue;
        uint32_t first = g_nstock;
        g_stock_failed = false;
        romfs_list(&g_rom, add_stock, &tid);
        if (g_stock_failed) g_nstock = first;
    }
}

static bool read_stock(void *ctx, const PackTarget *t, uint8_t **data, size_t *n, const char **why) {
    (void)ctx;
    if (!open_title(t->tid, why)) return false;
    u64 sz;
    if (R_FAILED(romfs_read(&g_rom, strstr(t->path, "/romfs/") + 6, data, &sz))) { *why = "system file not found"; return false; }
    *n = sz;
    return true;
}

static void draw(void) {
    ui_nx_begin();
    screens_draw(&g_v);
    ui_nx_end();
}

static void progress(void *ctx, int done, int total, const char *what) {
    g_v.screen = S_PROGRESS;
    g_v.ptitle = ctx; g_v.pwhat = tr_msg(what); g_v.pdone = done; g_v.ptotal = total;
    g_v.frame++;
    draw();
}

// ---- language: the console's, unless one is chosen here (sdmc:/switch/OpenPak-Home/settings.txt, only then) ----
#define SETTINGS DATA "/settings.txt"
#define SPLASH_MS 1500                   // shortest time the start-up splash is shown
#define DISCLAIMER_VERSION 1             // raise when the disclaimer changes: it is shown again
static char g_self[512] = "sdmc:/switch/OpenPak-Home/openpak-home.nro";   // this app on the SD card
static char g_home[512];                  // where it will be once it has left the old folder
static char g_built[20];                  // system version of the install, if known
static char g_seen[16];                   // app version whose news have been shown
static int g_agreed;                     // disclaimer version the user agreed to (0 = none)
static const char *const LANG_CODE[LANG_COUNT] = {"en", "zh", "ja", "de"};
static void apply_lang(void) {
    Lang l = g_v.lang_choice ? (Lang)(g_v.lang_choice - 1) : (Lang)g_v.lang_system;
    i18n_set(l);
    ui_font_zh_first(l == LANG_ZH);
}

static void load_lang(void) {
    u64 code = 0; SetLanguage sl = SetLanguage_ENUS;
    if (R_SUCCEEDED(setInitialize())) {
        if (R_SUCCEEDED(setGetSystemLanguage(&code))) setMakeLanguage(code, &sl);
        setExit();
    }
    g_v.lang_system = i18n_from_system((int)sl);
    g_v.lang_choice = 0;
    g_v.openpak_icons = true;
    g_v.uh_menu = false;
    g_v.keep5 = false;
    FILE *f = fopen(SETTINGS, "r");
    if (f) {
        char line[64];
        while (fgets(line, sizeof line, f)) {
            for (int l = 0; l < LANG_COUNT; l++)
                if (!strncmp(line, "lang ", 5) && !strncmp(line + 5, LANG_CODE[l], 2)) g_v.lang_choice = l + 1;
            if (!strncmp(line, "ultrahand on", 12)) g_v.uh_menu = true;
            if (!strncmp(line, "keep 5", 6)) g_v.keep5 = true;
            if (!strncmp(line, "icons stock", 11)) g_v.openpak_icons = false;
            if (!strncmp(line, "seen ", 5)) snprintf(g_seen, sizeof g_seen, "%.*s", (int)strcspn(line + 5, "\r\n"), line + 5);
            if (!strncmp(line, "agreed ", 7)) g_agreed = atoi(line + 7);
        }
        fclose(f);
    }
    apply_lang();
}

// Until 0.2.1 the app kept its folder at sdmc:/2on1: move it to sdmc:/switch/OpenPak-Home (a rename on the
// same card). If both exist, what is only in the old one moves in; nothing is overwritten, and
// whatever could not move stays where it was.
static bool is_dir(const char *p) { struct stat st; return !stat(p, &st) && S_ISDIR(st.st_mode); }
static void move_merge(const char *src, const char *dst) {
    struct stat st;
    if (stat(dst, &st)) { rename(src, dst); return; }
    if (!is_dir(src) || !S_ISDIR(st.st_mode)) return;
    DIR *d = opendir(src);
    if (!d) return;
    char (*names)[256] = malloc(64 * 256);               // on the heap: this recurses ~8 deep
    int n = 0;
    if (names)
        for (struct dirent *e; n < 64 && (e = readdir(d));)
            if (strcmp(e->d_name, ".") && strcmp(e->d_name, "..")) snprintf(names[n++], 256, "%s", e->d_name);
    closedir(d);
    for (int i = 0; i < n; i++) {
        char *a = malloc(2 * PATH_MAX);
        if (!a) break;
        snprintf(a, PATH_MAX, "%s/%s", src, names[i]);
        snprintf(a + PATH_MAX, PATH_MAX, "%s/%s", dst, names[i]);
        move_merge(a, a + PATH_MAX);
        free(a);
    }
    free(names);
    rmdir(src);
}
static int g_moved;                      // 0, or the note to show on the main menu (T_MOVED / T_MOVED_PART)
#define OLD_DATA "sdmc:/switch/2on1"      // until 1.9.0

static bool is_nro_name(const char *n) { size_t l = strlen(n); return l > 4 && !strcasecmp(n + l - 4, ".nro"); }

// What src holds moves into the app's folder; apps stay (this one is open: see settle_self).
// True if something had to stay because its name was taken.
static bool move_data(const char *src) {
    DIR *d = opendir(src);
    if (!d) return false;
    char (*names)[256] = malloc(64 * 256);
    int n = 0;
    if (names)
        for (struct dirent *e; n < 64 && (e = readdir(d));)
            if (strcmp(e->d_name, ".") && strcmp(e->d_name, "..") && !is_nro_name(e->d_name)) snprintf(names[n++], 256, "%s", e->d_name);
    closedir(d);
    bool left = false;
    for (int i = 0; i < n; i++) {
        char a[PATH_MAX], b[PATH_MAX];
        struct stat st;
        mkdir("sdmc:/switch", 0777);
        mkdir(DATA, 0777);
        snprintf(a, sizeof a, "%s/%s", src, names[i]);
        snprintf(b, sizeof b, "%s/%s", DATA, names[i]);
        move_merge(a, b);
        if (!stat(a, &st)) left = true;
    }
    free(names);
    rmdir(src);                                          // stays while something is in it
    return left;
}

static void migrate_old_folder(void) {
    const char *const OLD[] = {"sdmc:/2on1", OLD_DATA};
    for (int i = 0; i < 2; i++) {
        if (!is_dir(OLD[i])) continue;
        DIR *d = opendir(OLD[i]);
        bool any = false;                                // anything besides apps to move?
        for (struct dirent *e; d && !any && (e = readdir(d));)
            any = strcmp(e->d_name, ".") && strcmp(e->d_name, "..") && !is_nro_name(e->d_name);
        if (d) closedir(d);
        if (!any) continue;
        bool left = move_data(OLD[i]);
        if (left) g_moved = T_MOVED_PART;
        else if (!g_moved) g_moved = T_MOVED;
    }
    snprintf(g_home, sizeof g_home, "%s", g_self);
    struct stat st;
    if (!strncmp(g_self, OLD_DATA "/", sizeof OLD_DATA) && stat(DATA "/openpak-home.nro", &st))
        snprintf(g_home, sizeof g_home, "%s", DATA "/openpak-home.nro");
}

// An app started from the old folder moves too. Only after romfsExit(): the running NRO is open.
static void settle_self(void) {
    if (!strcmp(g_self, g_home)) return;
    mkdir("sdmc:/switch", 0777);
    mkdir(DATA, 0777);
    if (rename(g_self, g_home)) return;
    snprintf(g_self, sizeof g_self, "%s", g_home);
    rmdir(OLD_DATA);
}

// Only what differs from the defaults is written; nothing to write, no file (and no empty folder).
static void save_settings(void) {
    if (!g_v.lang_choice && !g_agreed && g_v.openpak_icons && !g_v.uh_menu && !g_v.keep5) { remove(SETTINGS); rmdir(DATA); return; }
    mkdir("sdmc:/switch", 0777);
    mkdir(DATA, 0777);
    FILE *f = fopen(SETTINGS, "w");
    if (!f) return;
    if (g_v.lang_choice) fprintf(f, "lang %s\n", LANG_CODE[g_v.lang_choice - 1]);
    if (!g_v.openpak_icons) fprintf(f, "icons stock\n");
    if (g_v.uh_menu) fprintf(f, "ultrahand on\n");
    if (g_v.keep5) fprintf(f, "keep 5\n");
    if (g_agreed) fprintf(f, "agreed %d\n", g_agreed);
    if (g_seen[0]) fprintf(f, "seen %s\n", g_seen);
    fclose(f);
}

static void save_lang(int choice) {
    g_v.lang_choice = choice;
    apply_lang();
    save_settings();
}

static void refresh_state(void) {
    Env e = {"sdmc:"};
    struct stat st;
    g_v.openpak = !stat("sdmc:/" OPENPAK_BRAND, &st);
    g_v.uh = !stat("sdmc:/config/ultrahand", &st);
    g_v.state = install_state(&e, &g_pack);
    installed_system(&e, g_built, sizeof g_built);
    g_v.off = g_v.state == STATE_BASIC && installed_off(&e);
    g_v.built_for = !g_v.off && g_v.state == STATE_BASIC && g_built[0] && strcmp(g_built, g_fw) ? g_built : NULL;
    g_v.reinstall = !g_v.off && g_v.state == STATE_BASIC && (g_v.built_for || openpak_changed(&e));
    g_v.nbackups = list_backups(&e, g_backups, 16);
    for (int i = 0; i < g_v.nbackups; i++) backup_system(&e, g_backups[i], g_backup_fw[i], sizeof g_backup_fw[i]);
    if (g_v.backup_sel >= g_v.nbackups) g_v.backup_sel = g_v.nbackups ? g_v.nbackups - 1 : 0;
}

static void stamp(char *out) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(out, 32, "%Y%m%d-%H%M%S", tm);
}

#define LAST_ERROR DATA "/last-error.txt"
#define REPORT DATA "/report.txt"
static bool g_about;                             // the dialog is About: X saves the error report
static void show(Screen s, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
static void show(Screen s, const char *fmt, ...) {
    va_list ap;
    g_about = false;
    va_start(ap, fmt);
    vsnprintf(g_message, sizeof g_message, fmt, ap);
    va_end(ap);
    g_v.screen = s;
    g_v.dsel = 0;                                // dialogs open on Cancel
    if (s == S_ERROR) {                          // kept for the error report
        mkdir("sdmc:/switch", 0777);
        mkdir(DATA, 0777);
        FILE *f = fopen(LAST_ERROR, "w");
        if (f) { fprintf(f, "v" APP_VERSION ", system %s\n%s\n", g_fw, g_message); fclose(f); }
    }
}

// The two successor sound archives from sdmc:/switch/OpenPak-Home/ns2, decompressed (once).
static bool load_successor_sounds(const char **why) {
    for (int k = 0; k < 2; k++) {
        const uint8_t **d = k ? &g_snd.ovl : &g_snd.sys;
        size_t *n = k ? &g_snd.ovl_n : &g_snd.sys_n;
        if (*d) continue;
        char path[256];
        snprintf(path, sizeof path, NS2_DIR "/%s", NS2_FILE_NAMES[k ? NS2_OVL_SND : NS2_SYS_SND]);
        FILE *f = fopen(path, "rb");
        if (!f) { *why = tr(T_ERR_SOUNDS); return false; }
        fseek(f, 0, SEEK_END); size_t rn = ftell(f); fseek(f, 0, SEEK_SET);
        uint8_t *raw = malloc(rn ? rn : 1);
        bool ok = raw && fread(raw, 1, rn, f) == rn;
        fclose(f);
        uint8_t *out = NULL;
        ok = ok && ns2_unzstd(raw, rn, &out, n);
        free(raw);
        if (!ok) { *why = tr(T_ERR_SOUNDS); return false; }
        *d = out;
    }
    return true;
}

// The pictures drawn from the successor's icons (once): from the HOME layout archive in sdmc:/switch/OpenPak-Home/ns2.
static bool load_successor_icons(const char **why) {
    static Ns2Art *art;
    if (art) { g_snd.art = art; return true; }
    char path[256];
    snprintf(path, sizeof path, NS2_DIR "/%s", NS2_FILE_NAMES[NS2_LAYOUT]);
    FILE *f = fopen(path, "rb");
    if (!f) { *why = tr(T_ERR_LAYOUT); return false; }
    fseek(f, 0, SEEK_END); size_t rn = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *raw = malloc(rn ? rn : 1), *lay = NULL;
    size_t ln = 0, bn = 0;
    bool ok = raw && fread(raw, 1, rn, f) == rn;
    fclose(f);
    ok = ok && ns2_unzstd(raw, rn, &lay, &ln);
    free(raw);
    const uint8_t *b = ok ? ns2_member(lay, ln, "__Combined.bntx", &bn) : NULL;
    Ns2Art *a = b ? malloc(sizeof *a) : NULL;
    const char *w = tr(T_ERR_LAYOUT);
    ok = a && ns2art_make(a, b, bn, &w);
    free(lay);
    if (!ok) { free(a); *why = w; return false; }
    art = a;
    g_snd.art = art;
    return true;
}

// The successor's HUD font, ready to draw digits (once).
static bool load_successor_font(const char **why) {
    static Ns2Hud *hud;
    if (hud) { g_snd.hud = hud; return true; }
    char path[256];
    snprintf(path, sizeof path, NS2_DIR "/%s", NS2_FILE_NAMES[NS2_FONT]);
    FILE *f = fopen(path, "rb");
    *why = tr(T_ERR_FONT);
    if (!f) return false;
    fseek(f, 0, SEEK_END); size_t rn = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *raw = malloc(rn ? rn : 1), *arc = NULL, *ttf = NULL;
    size_t an = 0, tn = 0;
    bool ok = raw && fread(raw, 1, rn, f) == rn;
    fclose(f);
    ok = ok && ns2_unzstd(raw, rn, &arc, &an) && ns2_font_ttf(arc, an, &ttf, &tn);
    free(raw); free(arc);
    if (ok) hud = ns2hud_open(ttf, tn);
    free(ttf);
    if (!hud) return false;
    g_snd.hud = hud;
    return true;
}

// The parts screen opens with the parts installed last (all screens the first time).
static void open_parts(void) {
    Env e = {"sdmc:"};
    uint32_t last = g_v.state == STATE_BASIC ? installed_parts(&e) : 0;
    g_v.parts = last ? last : PARTS_LAYOUT | (g_v.pro_ok ? PARTS_PRO : 0);
    if (!g_v.pro_ok) g_v.parts &= ~PARTS_PRO;
    g_v.parts &= ~PART_BIT(PART_BASE);           // goes with the screens, not a choice
    g_v.psel = 0;
    g_v.screen = S_PARTS;
}

static int count_bits(uint32_t m) { int n = 0; for (; m; m &= m - 1) n++; return n; }

static void confirm_install(void) {
    if (!(g_v.parts & (PARTS_LAYOUT | PARTS_SOUND))) {
        show(S_INFO, "%s", tr(g_v.parts & (PART_BIT(PART_ICONS) | PART_BIT(PART_HUD)) ? T_CHOOSE_SCREEN_PRO : T_CHOOSE_SCREEN));
        return;
    }
    int k = count_bits(g_v.parts & PARTS_LAYOUT);
    bool ico = k && (g_v.parts & (PART_BIT(PART_ICONS) | PART_BIT(PART_HUD))), snd = g_v.parts & PARTS_SOUND;
    char what[128], build[320];
    if (k == 12) snprintf(what, sizeof what, "%s", tr(T_CF_ALL));
    else if (k) snprintf(what, sizeof what, tr(T_CF_SOME), k);
    else snprintf(what, sizeof what, "%s", tr(T_CF_SOUNDS));
    snprintf(build, sizeof build, tr(T_CF_BUILD), what,
             ico && snd && k ? tr(T_CF_WITH_LOOK_SOUNDS) : ico ? tr(T_CF_WITH_LOOK) : k && snd ? tr(T_CF_AND_SOUNDS) : "");
    show(S_CONFIRM_INSTALL, "%s\n\n%s\n\n%s", build,
         tr(g_v.state == STATE_NONE ? T_CF_NONE : g_v.state == STATE_BASIC ? T_CF_BASIC : T_CF_OTHER), tr(T_CF_RESTARTS));
}

// After the stock check stopped an install: how many system files differ from the data pack, and
// the first few by name ("1000 Entrance.szs"), so a new system version can be reported.
static int stock_mismatches(char *list, size_t cap) {
    size_t o = 0;
    int cnt = 0;
    list[0] = 0;
    for (uint32_t i = 0; i < g_pack.count; i++) {
        const PackTarget *t = &g_pack.t[i];
        uint8_t *d = NULL, h[20];
        size_t n = 0;
        const char *why = "";
        progress((void *)tr(T_PR_INSTALLING), (int)i, (int)g_pack.count, tr(T_PR_PREPARING));
        bool same = read_stock(NULL, t, &d, &n, &why);
        if (same) { sha1_fn(h, d, n); same = !memcmp(h, t->stock_sha1, 20); }
        free(d);
        if (same) continue;
        if (cnt++ < 4) {
            const char *base = strrchr(t->path, '/');
            o += snprintf(list + o, o < cap ? cap - o : 0, "%s%.4s %s", cnt > 1 ? "\n" : "",
                          t->path + 12, base ? base + 1 : t->path);
        }
    }
    if (cnt > 4 && o < cap) snprintf(list + o, cap - o, "\n\xe2\x80\xa6");
    return cnt;
}

static void run(Screen what) {
    const char *titles[] = {tr(T_PR_INSTALLING), tr(T_PR_REMOVING), tr(T_PR_RESTORING)};
    int k = what == S_CONFIRM_INSTALL ? 0 : what == S_CONFIRM_REMOVE ? 1 : 2;
    char st[32];
    stamp(st);
    Env e = {"sdmc:", sha1_fn, read_stock, NULL, progress, (void *)titles[k], st, false, g_fw, g_stock, g_nstock, !g_v.openpak_icons, APP_VERSION,
             g_v.uh && g_v.uh_menu, strncmp(g_home, "sdmc:", 5) ? g_home : g_home + 5};
    const char *why = "";
    char name[32];
    snprintf(name, sizeof name, "%s", g_backups[g_v.backup_sel]);
    if (k == 0 && (g_v.parts & PARTS_SOUND) && !load_successor_sounds(&why)) { show(S_ERROR, "%s", tr_msg(why)); return; }
    if (k == 0 && (g_v.parts & PART_BIT(PART_ICONS)) && (g_v.parts & PARTS_LAYOUT)) {
        progress((void *)titles[0], 0, 1, tr(T_PR_ICONS));
        if (!load_successor_icons(&why)) { show(S_ERROR, "%s", tr_msg(why)); return; }
    }
    if (k == 0 && (g_v.parts & PART_BIT(PART_HUD)) && (g_v.parts & PARTS_LAYOUT) && !load_successor_font(&why)) {
        show(S_ERROR, "%s", tr_msg(why)); return;
    }
    bool ok = k == 0 ? install_parts(&e, &g_pack, g_v.parts, &g_snd, &why) : k == 1 ? uninstall_all(&e, &g_pack, &why)
                     : restore_backup(&e, &g_pack, name, &why);
    if (ok && k != 2 && g_v.keep5) prune_backups(&e, 5);
    char bk[160] = "";
    if (k != 2) snprintf(bk, sizeof bk, tr(T_DONE_BACKUP), st);
    if (ok) show(S_RESTART, "%s\n%s%s", tr(k == 0 ? T_DONE_INSTALL : k == 1 ? T_DONE_REMOVE : T_DONE_RESTORE), tr(T_DONE_RESTART), bk);
    else if (k == 0 && !strcmp(why, "stock file differs (firmware?)")) {
        char list[200];
        int cnt = stock_mismatches(list, sizeof list);
        show(S_ERROR, tr(T_ERR_STOCK), g_fw, cnt, list);
    }
    else show(S_ERROR, "%s", tr_msg(why));
}

static bool g_delete_all;                        // the delete question is about every backup

static void delete_selected(void) {
    Env e = {"sdmc:"};
    const char *why = NULL;
    bool ok = true;
    if (g_delete_all) {                          // the list holds only the newest: ask again until empty
        while (ok && list_backups(&e, g_backups, 16) > 0) ok = delete_backup(&e, g_backups[0], &why);
    } else ok = delete_backup(&e, g_backups[g_v.backup_sel], &why);
    if (!ok) { show(S_ERROR, tr(T_DELETE_FAILED), tr_msg(why)); return; }
    refresh_state();
    g_v.screen = S_BACKUPS;
}

// What helps to find a fault, as a text file to pass on. Nothing about the console's user.
static void save_report(void) {
    refresh_state();
    mkdir("sdmc:/switch", 0777);
    mkdir(DATA, 0777);
    FILE *f = fopen(REPORT, "w");
    if (!f) { show(S_ABOUT, "%s", tr(T_REPORT_FAILED)); return; }
    Env e = {"sdmc:"};
    struct stat st;
    fprintf(f, "OpenPak HOME %s\nsystem: %s%s\nlanguage: %s\n", APP_VERSION, g_fw, g_v.fw_ok ? "" : " (untested)",
            LANG_CODE[g_v.lang_choice ? g_v.lang_choice - 1 : g_v.lang_system]);
    fprintf(f, "design: %s\nbuilt for: %s\nparts: %x\nreinstall needed: %s\n",
            g_v.off ? "off (Ultrahand)" : g_v.state == STATE_BASIC ? "installed" : g_v.state == STATE_OTHER ? "other files" : "not installed",
            g_built[0] ? g_built : "-", (unsigned)(g_v.state == STATE_BASIC ? installed_parts(&e) : 0), g_v.reinstall ? "yes" : "no");
    fprintf(f, "openpak branding: %s\nopenpak icons: %s\n", g_v.openpak ? "found" : "not found", g_v.openpak_icons ? "on" : "off");
    fprintf(f, "ultrahand: %s\nultrahand menu: %s, package %s\nkeep 5 backups: %s\nbackups: %d\n", g_v.uh ? "yes" : "no",
            g_v.uh_menu ? "on" : "off", stat("sdmc:/switch/.packages/OpenPak HOME/package.ini", &st) ? "absent" : "present",
            g_v.keep5 ? "on" : "off", g_v.nbackups);
    FILE *l = fopen(LAST_ERROR, "r");
    if (l) {
        char line[256];
        fputs("\nlast error:\n", f);
        while (fgets(line, sizeof line, l)) fputs(line, f);
        fclose(l);
    }
    bool ok = !ferror(f);
    if (fclose(f)) ok = false;
    show(S_ABOUT, "%s", tr(ok ? T_REPORT_SAVED : T_REPORT_FAILED));
}

static void pretty(const char *s, char *out, size_t n) {
    snprintf(out, n, "%.4s-%.2s-%.2s  %.2s:%.2s:%.2s", s, s + 4, s + 6, s + 9, s + 11, s + 13);
}

static bool prepare(char *err, size_t n) {
    u32 v = hosversionGet();
    snprintf(g_fw, sizeof g_fw, "%u.%u.%u", HOSVER_MAJOR(v), HOSVER_MINOR(v), HOSVER_MICRO(v));
    g_v.fw = g_fw;
    // The data pack made for this system version (romfs:/basic-<version>.pack.z), else the default
    // one (romfs:/basic.pack.z, made for 23.5.0; 23.6.0's system files are identical to 23.5.0's).
    // Each pack checks every system file it reads.
    // Packs are stored compressed (tools/zpack.py: '2OZ1', u32 pack size, zlib stream).
    char pack[64];
    snprintf(pack, sizeof pack, "romfs:/basic-%s.pack.z", g_fw);
    FILE *f = fopen(pack, "rb");
    g_v.fw_ok = f || (HOSVER_MAJOR(v) == 23 && (HOSVER_MINOR(v) == 5 || HOSVER_MINOR(v) == 6));
    if (!f) f = fopen("romfs:/basic.pack.z", "rb");
    if (!f) { snprintf(err, n, "%s", tr(T_ERR_NO_PACK)); return false; }
    fseek(f, 0, SEEK_END); size_t zn = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *z = malloc(zn ? zn : 1);
    bool rd = z && fread(z, 1, zn, f) == zn && zn > 8 && !memcmp(z, "2OZ1", 4);
    fclose(f);
    uLongf pn = rd ? (uLongf)(z[4] | z[5] << 8 | z[6] << 16 | (uint32_t)z[7] << 24) : 0;
    g_pack_data = rd ? malloc(pn ? pn : 1) : NULL;
    rd = g_pack_data && uncompress(g_pack_data, &pn, z + 8, zn - 8) == Z_OK;
    free(z);
    if (!rd || !pack_parse(&g_pack, g_pack_data, pn)) { snprintf(err, n, "%s", tr(T_ERR_BAD_PACK)); return false; }
    if (R_FAILED(ncmInitialize()) || R_FAILED(ncmOpenContentMetaDatabase(&g_db, NcmStorageId_BuiltInSystem)) ||
        R_FAILED(ncmOpenContentStorage(&g_cs, NcmStorageId_BuiltInSystem))) { snprintf(err, n, "%s", tr(T_ERR_STORAGE)); return false; }
    progress((void *)tr(T_PR_PREPARING), 0, 0, tr(T_PR_KEYS));
    char dlog[1024] = "";
    if (!keys_derive(&g_keys, dlog, sizeof dlog)) {
        // fall back to a Lockpick_RCM key file
        if (!keys_from_file(&g_keys, "sdmc:/switch/prod.keys")) {
            snprintf(err, n, "%s", tr(T_ERR_KEYS));
            return false;
        }
    }
    list_stock();
    Env e = {"sdmc:"};
    e.app_version = APP_VERSION;
    e.installer = strncmp(g_home, "sdmc:", 5) ? g_home : g_home + 5;
    refresh_ultrahand(&e);
    refresh_state();
    // 2on1 UI Pro is offered only when the user has put the files there (nothing hints at it otherwise)
    g_v.pro = ns2_folder_exists(NS2_DIR) && g_pack.npro > 0;    // and only if this pack can make it
    if (g_v.pro) {
        progress((void *)tr(T_PR_PREPARING), 0, 0, tr(T_PR_NS2));
        g_v.pro_ok = ns2_check(NS2_DIR, &g_ns2);
        g_v.ns2 = &g_ns2;
    }
    return true;
}

// HOME's sounds: 2on1's archive when it is installed (what HOME plays), else the system's own.
static void load_sounds(void) {
    uint8_t *d = NULL; size_t n = 0;
    FILE *f = fopen("sdmc:/atmosphere/contents/0100000000001000/romfs/sound/qlaunch.bfsar", "rb");
    if (f) {
        fseek(f, 0, SEEK_END); n = ftell(f); fseek(f, 0, SEEK_SET);
        d = malloc(n);
        if (!d || fread(d, 1, n, f) != n) { free(d); d = NULL; }
        fclose(f);
    }
    if (!d) {
        PackTarget t = {0};
        t.tid = 0x0100000000001000ULL;
        snprintf(t.path, sizeof t.path, "0100000000001000/romfs/sound/qlaunch.bfsar");
        const char *why;
        if (!read_stock(NULL, &t, &d, &n, &why)) return;
    }
    audio_init(d, n);
    free(d);
}

// ---- the start-up check for a newer release, beside the menu so nothing waits for it ----
static Thread g_checker;
static bool g_checking;
static volatile int g_found;                     // set by the thread: 1 = g_found_tag is newer
static char g_found_tag[32];

static void check_thread(void *arg) {
    (void)arg;
    char err[128];
    g_found = update_check(APP_VERSION, g_found_tag, sizeof g_found_tag, err, sizeof err);
}

static void check_start(void) {
    if (R_FAILED(threadCreate(&g_checker, check_thread, NULL, NULL, 0x80000, 0x2C, -2))) return;
    g_checking = R_SUCCEEDED(threadStart(&g_checker));
    if (!g_checking) threadClose(&g_checker);
}

static void check_join(void) {                   // before the network is used again, and on exit
    if (!g_checking) return;
    threadWaitForExit(&g_checker);
    threadClose(&g_checker);
    g_checking = false;
}

// Once after an update: what is new.
static bool g_news;
static void show_news(void) {
    g_news = false;
    snprintf(g_seen, sizeof g_seen, "%s", APP_VERSION);
    save_settings();
    show(S_ABOUT, "%s", tr(T_NEWS));
}

// After the splash (and the disclaimer the first time): the main menu, with HOME's start-up sound.
static void start_main(void) {
    g_v.splash = false;
    g_v.screen = S_MAIN;
    load_sounds();
    audio_play(SND_STARTUP);
    check_start();
    if (g_moved) { show(S_ABOUT, "%s", tr(g_moved)); g_moved = 0; }   // once, over the main menu
    g_news = strcmp(g_seen, APP_VERSION) != 0;
    if (g_v.built_for) show(S_ABOUT, tr(T_WARN_FIRMWARE), g_v.built_for, g_v.fw);   // the news follow
    else if (g_news && g_v.screen == S_MAIN) show_news();
}

// ---- update: replace this NRO with the newest release and start it again ----

static void update_progress(int percent) { progress((void *)tr(T_UP_DOWNLOADING), percent, 100, ""); }

static char g_new_tag[32];                       // the release the update question is about

// The release notes as dialog text: whole items only, as many as fit.
static void short_notes(const char *in, char *out, size_t n) {
    size_t o = 0;
    int rows = 0;
    out[0] = 0;
    while (*in) {
        size_t len = strcspn(in, "\r\n");
        char item[400];
        size_t k = 0;
        const char *p = in, *end = in + len;
        if (len > 2 && !strncmp(p, "- ", 2)) { k = (size_t)snprintf(item, sizeof item, "\xe2\x80\xa2 "); p += 2; }
        for (; p < end && k + 1 < sizeof item; p++) if (*p != '*' && *p != '`') item[k++] = *p;
        item[k] = 0;
        if (k) {
            rows += 1 + (int)(k / 60);
            if (rows > 8 || o + k + 8 >= n) { snprintf(out + o, n - o, "\n\xe2\x80\xa6"); return; }
            o += (size_t)snprintf(out + o, n - o, "%s%s", o ? "\n" : "", item);
        }
        in += len;
        while (*in == '\r' || *in == '\n') in++;
    }
}

// Look for a newer release and ask, with what is new in it.
static void ask_update(void) {
    char err[128] = "";
    progress((void *)tr(T_UP_CHECKING), 0, 0, "");
    check_join();
    int r = update_check(APP_VERSION, g_new_tag, sizeof g_new_tag, err, sizeof err);
    if (r == 0) { show(S_ABOUT, "%s\n\nv" APP_VERSION, tr(T_UP_LATEST)); return; }
    if (r < 0) { show(S_ABOUT, tr(T_UP_FAILED), err); return; }
    static char notes[3000], text[800];
    text[0] = 0;
    Lang l = g_v.lang_choice ? (Lang)(g_v.lang_choice - 1) : (Lang)g_v.lang_system;
    if (update_notes(g_new_tag, l == LANG_DE ? "de" : "en", notes, sizeof notes)) short_notes(notes, text, sizeof text);
    show(S_CONFIRM_UPDATE, tr(T_UP_CONFIRM), g_new_tag, text);
    g_v.dsel = 1;
}

static bool update_self(void) {                  // true: leave the app, the new version starts
    char err[128] = "", part[520];
    snprintf(part, sizeof part, "%s.part", g_self);
    if (update_download(g_new_tag, part, update_progress, err, sizeof err)) {
        romfsExit();                             // the running NRO is open for its romfs
        remove(g_self);
        if (!rename(part, g_self)) {
            settle_self();
            if (envHasNextLoad()) {
                char args[540];
                snprintf(args, sizeof args, "\"%s\"", g_self);
                envSetNextLoad(g_self, args);
            }
            return true;
        }
        snprintf(err, sizeof err, "SD: %s.part", "openpak-home.nro");
        romfsInit();
    }
    show(S_ABOUT, tr(T_UP_FAILED), err);
    return false;
}

// What A (or a tap) does on the current screen.
static bool activate(void) {                     // false = leave the app
    char d[40];
    switch (g_v.screen) {
    case S_MAIN:
        switch (g_v.sel) {
        case MAIN_INSTALL: open_parts(); break;
        case MAIN_RESTORE: refresh_state(); g_v.backup_sel = 0; g_v.screen = S_BACKUPS; break;
        case MAIN_REMOVE:
            show(S_CONFIRM_REMOVE, "%s", tr(T_CF_REMOVE));
            break;
        case MAIN_UPDATE: ask_update(); break;
        default: return false;
        }
        break;
    case S_PARTS: {
        int item = screens_parts_item(&g_v, g_v.psel);
        if (item == ITEM_INSTALL) confirm_install();
        else if (item == ITEM_OPENPAK) { g_v.openpak_icons = !g_v.openpak_icons; save_settings(); }
        else if (item == ITEM_ULTRAHAND) { g_v.uh_menu = !g_v.uh_menu; save_settings(); }
        else if (item < PART_COUNT) g_v.parts ^= PART_BIT(item);
        else if (item == ITEM_NS2) { char t[1024]; screens_ns2_text(&g_v, t, sizeof t); show(S_INFO, "%s", t); }
        break;
    }
    case S_BACKUPS:
        if (g_v.nbackups) {
            pretty(g_backups[g_v.backup_sel], d, sizeof d);
            const char *bfw = g_backup_fw[g_v.backup_sel];
            char warn[320] = "";
            if (!bfw[0]) snprintf(warn, sizeof warn, tr(T_CF_RESTORE_UNKNOWN), g_fw);
            else if (strcmp(bfw, g_fw)) snprintf(warn, sizeof warn, tr(T_CF_RESTORE_OTHER), bfw, g_fw);
            show(S_CONFIRM_RESTORE, tr(T_CF_RESTORE), d, warn);
        }
        break;
    case S_CONFIRM_INSTALL: case S_CONFIRM_REMOVE: case S_CONFIRM_RESTORE:
        if (g_v.dsel == 1) run(g_v.screen);
        else g_v.screen = screens_under(g_v.screen);
        break;
    case S_CONFIRM_DELETE:
        if (g_v.dsel == 1) delete_selected();
        else g_v.screen = S_BACKUPS;
        break;
    case S_CONFIRM_UPDATE:
        if (g_v.dsel != 1) g_v.screen = S_MAIN;
        else if (update_self()) return false;
        break;
    case S_RESTART:
        if (R_SUCCEEDED(spsmInitialize())) spsmShutdown(true);
        break;
    case S_INFO:
        g_v.screen = S_PARTS;
        break;
    case S_ABOUT:
        g_v.screen = S_MAIN;
        if (g_news) show_news();
        break;
    case S_LANG:
        save_lang(g_v.lsel);
        g_v.screen = S_MAIN;
        break;
    case S_DISCLAIMER:
        if (g_v.dsel == 0) return false;             // Quit
        g_agreed = DISCLAIMER_VERSION;
        snprintf(g_seen, sizeof g_seen, "%s", APP_VERSION);   // a first start has no news
        save_settings();
        start_main();
        break;
    case S_ERROR:
        if (g_v.fatal) return false;
        refresh_state();
        g_v.screen = S_MAIN;
        break;
    default: break;
    }
    return true;
}

static void back(void) {
    switch (g_v.screen) {
    case S_BACKUPS: case S_PARTS: g_v.screen = S_MAIN; break;
    case S_CONFIRM_INSTALL: case S_CONFIRM_REMOVE: case S_CONFIRM_RESTORE: case S_CONFIRM_DELETE: case S_CONFIRM_UPDATE:
        g_v.screen = screens_under(g_v.screen); break;
    case S_ERROR: if (!g_v.fatal) { refresh_state(); g_v.screen = S_MAIN; } break;
    case S_INFO: g_v.screen = S_PARTS; break;
    case S_ABOUT: g_v.screen = S_MAIN; if (g_news) show_news(); break;
    case S_LANG: g_v.screen = S_MAIN; break;
    default: break;
    }
}

// Up/down in lists: one step on the press; held, it repeats after a short pause. On the D-pad the
// repeat is steady; on a stick it speeds up with the tilt, so a full tilt runs down a list quickly.
static int list_step(PadState *pad, u64 down) {
    static int held, dir;
    if (down & HidNpadButton_AnyDown) { held = 0; dir = 1; return 1; }
    if (down & HidNpadButton_AnyUp) { held = 0; dir = -1; return -1; }
    u64 b = padGetButtons(pad);
    int d = (b & HidNpadButton_AnyDown) ? 1 : (b & HidNpadButton_AnyUp) ? -1 : 0;
    if (!d || d != dir) { held = 0; dir = d; return 0; }
    held++;
    if (held < 18) return 0;                                 // ~0.3 s before repeating
    int every = 6;                                           // D-pad: 10 rows a second
    if (!(b & (HidNpadButton_Up | HidNpadButton_Down))) {    // stick: 6 (half tilt) .. 2 frames (full)
        HidAnalogStickState l = padGetStickPos(pad, 0), r = padGetStickPos(pad, 1);
        int y = abs(l.y) > abs(r.y) ? abs(l.y) : abs(r.y);
        float t = (y - 16384) / 16383.0f;
        t = t < 0 ? 0 : t > 1 ? 1 : t;
        every = 6 - (int)(t * 4 + 0.5f);
    }
    return (held - 18) % every == 0 ? d : 0;
}

int main(int argc, char *argv[]) {
    if (argc > 0 && strstr(argv[0], ".nro")) snprintf(g_self, sizeof g_self, "%s", argv[0]);
    romfsInit();
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);
    hidInitializeTouchScreen();
    if (!ui_nx_init()) { romfsExit(); return 1; }
    ColorSetId theme = ColorSetId_Dark;
    if (R_SUCCEEDED(setsysInitialize())) { setsysGetColorSetId(&theme); setsysExit(); }
    g_v.light = theme == ColorSetId_Light;
    g_v.backups = (const char (*)[32])g_backups;
    g_v.backup_fw = (const char (*)[16])g_backup_fw;
    g_v.message = g_message;
    migrate_old_folder();
    rescue_install("sdmc:", "romfs:");
    load_lang();
    g_v.splash = true;
    u64 t0 = armGetSystemTick();
    progress(NULL, 0, 0, tr(T_PR_PREPARING));
    char err[512];
    bool ok = prepare(err, sizeof err);
    // The splash stays at least SPLASH_MS even when preparing is quick, with the step line cleared.
    while (armTicksToNs(armGetSystemTick() - t0) < SPLASH_MS * 1000000ull && appletMainLoop())
        progress(NULL, 0, 0, "");
    if (!ok) { show(S_ERROR, "%s", err); g_v.fatal = true; }
    else if (g_agreed < DISCLAIMER_VERSION) { show(S_DISCLAIMER, "%s", tr(T_DISCLAIMER)); g_v.dsel = 1; }
    else {
        start_main();
        // "--remove" (from the Switch Patcher): open the removal question straight away.
        if (argc > 1 && !strcmp(argv[1], "--remove")) show(S_CONFIRM_REMOVE, "%s", tr(T_CF_REMOVE));
        // "--install": the same for installing, with the last or default choice of parts.
        if (argc > 1 && !strcmp(argv[1], "--install")) { open_parts(); confirm_install(); }
    }
    bool touching = false;
    int tx = 0, ty = 0;
    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 k = padGetButtonsDown(&pad);
        HidTouchScreenState ts = {0};
        if (hidGetTouchScreenStates(&ts, 1)) {
            if (ts.count) { touching = true; tx = ts.touches[0].x; ty = ts.touches[0].y; }
            else if (touching) {                     // tap on release: select, then act
                touching = false;
                int i = screens_hit(&g_v, tx, ty);
                if (i >= 0) {
                    if (g_v.screen == S_MAIN) g_v.sel = i;
                    else if (g_v.screen == S_BACKUPS) g_v.backup_sel = i;
                    else if (g_v.screen == S_PARTS) g_v.psel = i;
                    else if (g_v.screen == S_LANG) g_v.lsel = i;
                    else g_v.dsel = i;
                    k |= HidNpadButton_A;
                }
            }
        }
        bool list = g_v.screen == S_MAIN || g_v.screen == S_BACKUPS || g_v.screen == S_PARTS || g_v.screen == S_LANG;
        int *sel = g_v.screen == S_MAIN ? &g_v.sel : g_v.screen == S_PARTS ? &g_v.psel : g_v.screen == S_LANG ? &g_v.lsel : &g_v.backup_sel;
        int n = g_v.screen == S_MAIN ? MAIN_COUNT : g_v.screen == S_PARTS ? screens_parts_count(&g_v) : g_v.screen == S_LANG ? LANG_ROWS : g_v.nbackups;
        bool dialog = (g_v.screen >= S_CONFIRM_INSTALL && g_v.screen <= S_CONFIRM_UPDATE) || g_v.screen == S_DISCLAIMER;
        if (list) {
            int step = list_step(&pad, k);
            if (step) {
                int to = *sel + step;
                if (to >= 0 && to < n) { *sel = to; audio_play(SND_NAVI); }
                else if (k & (HidNpadButton_AnyDown | HidNpadButton_AnyUp)) audio_play(SND_LIMIT);  // only on the press
            }
        }
        if (dialog && (k & HidNpadButton_AnyLeft)) { if (g_v.dsel != 0) audio_play(SND_FOCUS); else audio_play(SND_LIMIT); g_v.dsel = 0; }
        if (dialog && (k & HidNpadButton_AnyRight)) { if (g_v.dsel != 1) audio_play(SND_FOCUS); else audio_play(SND_LIMIT); g_v.dsel = 1; }
        if ((k & HidNpadButton_Plus) && g_v.screen != S_RESTART) break;
        if ((k & HidNpadButton_X) && g_v.screen == S_BACKUPS && g_v.nbackups) {
            char d[40];
            pretty(g_backups[g_v.backup_sel], d, sizeof d);
            g_delete_all = false;
            show(S_CONFIRM_DELETE, tr(T_CF_DELETE), d);
            audio_play(SND_DIALOG);
            k &= ~(u64)HidNpadButton_A;
        }
        if ((k & HidNpadButton_Y) && g_v.screen == S_BACKUPS && g_v.nbackups) {
            g_delete_all = true;
            show(S_CONFIRM_DELETE, "%s", tr(T_CF_DELETE_ALL));
            audio_play(SND_DIALOG);
            k &= ~(u64)HidNpadButton_A;
        }
        if ((k & HidNpadButton_Minus) && g_v.screen == S_BACKUPS) {
            g_v.keep5 = !g_v.keep5;                  // applies from the next install or removal
            save_settings();
            audio_play(SND_FOCUS);
        }
        if ((k & HidNpadButton_X) && g_v.screen == S_ABOUT && g_about) {
            audio_play(SND_DECIDE);
            save_report();
            k &= ~(u64)HidNpadButton_A;
        }
        if ((k & HidNpadButton_Minus) && g_v.screen == S_MAIN && !g_v.fatal) {
            audio_play(SND_DECIDE);
            g_v.lsel = g_v.lang_choice;
            g_v.screen = S_LANG;
            audio_play(SND_DIALOG);
        }
        if ((k & HidNpadButton_Y) && g_v.screen == S_MAIN && !g_v.fatal) {
            audio_play(SND_DECIDE);
            show(S_ABOUT, "%s", tr(T_ABOUT));
            g_about = true;
            audio_play(SND_DIALOG);
        }
        if ((k & HidNpadButton_X) && g_v.screen == S_PARTS) {
            audio_play(SND_DECIDE);
            confirm_install();
            audio_play(SND_DIALOG);
            k &= ~(u64)HidNpadButton_A;
        }
        if (k & HidNpadButton_B) {
            if (g_v.screen == S_MAIN || g_v.screen == S_DISCLAIMER || (g_v.screen == S_ERROR && g_v.fatal)) break;
            if (g_v.screen != S_RESTART) audio_play(SND_BACK);
            back();
        }
        if (k & HidNpadButton_A) {
            Screen before = g_v.screen;
            bool quiet = false;
            int it = before == S_PARTS ? screens_parts_item(&g_v, g_v.psel) : ITEM_INSTALL;
            bool sw = it < PART_COUNT || it == ITEM_OPENPAK || it == ITEM_ULTRAHAND;
            if (!quiet) audio_play(sw ? SND_FOCUS : SND_DECIDE);
            if (!activate()) break;
            bool opened = g_v.screen != before && ((g_v.screen >= S_CONFIRM_INSTALL && g_v.screen <= S_CONFIRM_UPDATE) ||
                                                   g_v.screen == S_RESTART || g_v.screen == S_ERROR || g_v.screen == S_INFO || g_v.screen == S_ABOUT);
            if (opened) audio_play(SND_DIALOG);
        }
        g_v.frame++;
        if (g_found == 1) g_v.update = g_found_tag;
        draw();                                      // every frame: the cursor turns
    }
    check_join();
    audio_exit();
    if (g_rom_tid) romfs_close(&g_rom);
    if (g_keys.spl) splCryptoExit();
    ncmContentStorageClose(&g_cs);
    ncmContentMetaDatabaseClose(&g_db);
    ncmExit();
    pack_free(&g_pack);
    free(g_pack_data);
    free(g_stock);
    ui_nx_exit();
    romfsExit();
    settle_self();
    return 0;
}
