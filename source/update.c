#include "update.h"
#include <curl/curl.h>
#include <stdio.h>
#include <string.h>
#include <switch.h>

#define RELEASES "https://github.com/tiderunner/2on1-installer-OpenPak/releases"

static UpdateProgress report;

static int on_progress(void *u, curl_off_t total, curl_off_t now, curl_off_t a, curl_off_t b) {
    static int last = -1;
    int pc = total > 0 ? (int)(now * 100 / total) : 0;
    (void)u; (void)a; (void)b;
    if (report && pc != last) report(last = pc);
    return appletMainLoop() ? 0 : 1;
}

static CURL *setup(const char *url) {
    CURL *c = curl_easy_init();
    if (!c) return NULL;
    curl_easy_setopt(c, CURLOPT_URL, url);
    curl_easy_setopt(c, CURLOPT_USERAGENT, "2on1-installer-openpak");
    curl_easy_setopt(c, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(c, CURLOPT_FAILONERROR, 1L);
    curl_easy_setopt(c, CURLOPT_CONNECTTIMEOUT, 10L);
    curl_easy_setopt(c, CURLOPT_LOW_SPEED_LIMIT, 1000L);
    curl_easy_setopt(c, CURLOPT_LOW_SPEED_TIME, 30L);
    return c;
}

static bool online(char *err, size_t errn) {
    if (R_FAILED(socketInitializeDefault())) { snprintf(err, errn, "network"); return false; }
    curl_global_init(CURL_GLOBAL_DEFAULT);
    return true;
}

static void offline(void) { curl_global_cleanup(); socketExit(); }

static long number(const char *v) {
    int a = 0, b = 0, c = 0;
    if (*v == 'v' || *v == 'V') v++;
    if (sscanf(v, "%d.%d.%d", &a, &b, &c) < 1) return -1;
    return a * 1000000L + b * 1000L + c;
}

int update_check(const char *current, char *tag, size_t tagn, char *err, size_t errn) {
    if (!online(err, errn)) return -1;
    int result = -1;
    CURL *c = setup(RELEASES "/latest");       // redirects to .../releases/tag/<tag>
    snprintf(err, errn, "network");
    if (c) {
        curl_easy_setopt(c, CURLOPT_TIMEOUT, 8L);       // also bounds the wait on exit
        curl_easy_setopt(c, CURLOPT_NOBODY, 1L);
        CURLcode r = curl_easy_perform(c);
        char *url = NULL;
        curl_easy_getinfo(c, CURLINFO_EFFECTIVE_URL, &url);
        const char *t = url ? strstr(url, "/releases/tag/") : NULL;
        if (r != CURLE_OK) snprintf(err, errn, "%s", curl_easy_strerror(r));
        else if (t && number(t + 14) >= 0) {
            snprintf(tag, tagn, "%s", t + 14);
            result = number(tag) > number(current);
        } else snprintf(err, errn, "no release");
        curl_easy_cleanup(c);
    }
    offline();
    return result;
}

typedef struct { char *p; size_t n, cap; } Text;

static size_t to_text(char *d, size_t s, size_t n, void *u) {
    Text *t = u;
    size_t len = s * n, room = t->cap - 1 - t->n;
    memcpy(t->p + t->n, d, len < room ? len : room);
    t->n += len < room ? len : room;
    t->p[t->n] = 0;
    return len;                                  // the rest is dropped
}

bool update_notes(const char *tag, const char *lang, char *out, size_t n) {
    char url[256], err[64];
    Text t = {out, 0, n};
    out[0] = 0;
    snprintf(url, sizeof url, RELEASES "/download/%s/notes-%s.txt", tag, lang);
    if (!online(err, sizeof err)) return false;
    CURL *c = setup(url);
    bool ok = false;
    if (c) {
        curl_easy_setopt(c, CURLOPT_TIMEOUT, 8L);
        curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, to_text);
        curl_easy_setopt(c, CURLOPT_WRITEDATA, &t);
        ok = curl_easy_perform(c) == CURLE_OK;
        curl_easy_cleanup(c);
    }
    offline();
    return ok && out[0];
}

static bool is_nro(const char *path) {
    char magic[4] = {0};
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    bool ok = !fseek(f, 0x10, SEEK_SET) && fread(magic, 1, 4, f) == 4 && !memcmp(magic, "NRO0", 4);
    fclose(f);
    return ok;
}

bool update_download(const char *tag, const char *path, UpdateProgress progress, char *err, size_t errn) {
    char url[256];
    snprintf(url, sizeof url, RELEASES "/download/%s/2on1-installer.nro", tag);
    if (!online(err, errn)) return false;
    FILE *f = fopen(path, "wb");
    CURL *c = f ? setup(url) : NULL;
    bool ok = false;
    snprintf(err, errn, "SD");
    if (c) {
        report = progress;
        curl_easy_setopt(c, CURLOPT_WRITEDATA, f);
        curl_easy_setopt(c, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(c, CURLOPT_XFERINFOFUNCTION, on_progress);
        CURLcode r = curl_easy_perform(c);
        ok = r == CURLE_OK;
        if (!ok) snprintf(err, errn, "%s", curl_easy_strerror(r));
        curl_easy_cleanup(c);
    }
    if (f && fclose(f) != 0) ok = false;
    offline();
    if (ok && !is_nro(path)) { ok = false; snprintf(err, errn, "not an NRO"); }
    if (!ok) remove(path);
    return ok;
}
