// The Ultrahand package written after an install (see write_ultrahand in install.c): a quick switch
// for what is already built. Each choice swaps files and restarts to hekate, as HOME cannot reload
// its files while it runs. Names are English; Ultrahand picks the translation from lang/.
#define UH_HOME "atmosphere/contents/0100000000001000/romfs/lyt/ResidentMenu.szs"
#define UH_NOTE "[Note]\n;mode=table\n'Hold A' 'restart to hekate'\n\n"

static const char UH_HEAD[] =
    ";title=2on1 UI\n;creator=TideRuNNeR\n;version=%s\n;about=Switch 2on1 without the installer.\n\n";

// Only when both pictures of HOME were built (OpenPak is set up).
#define UH_ICON(title, head, file) \
    "[" head "]\n[*" title "]\n" UH_NOTE \
    "[Restart with " title "]\n;hold=true\n" \
    "try:\npath_exists /" UH_HOME "\n" \
    "copy ./icons/" file " /" UH_HOME "\n" \
    "copy ./icons/" file " ./sd/" UH_HOME "\n" \
    "reboot hekate\n" \
    "try:\ncopy ./icons/" file " ./sd/" UH_HOME "\nreboot hekate\n\n"

static const char UH_ICONS[] = UH_ICON("Stock icons", "Stock", "stock.szs") UH_ICON("OpenPak icons", "OpenPak", "openpak.szs");

static const char UH_POWER[] =
    "[Off]\n[*2on1 off]\n" UH_NOTE
    "[Restart without 2on1]\n;hold=true\nmirror_delete ./sd/ /\nreboot hekate\n\n"
    "[On]\n[*2on1 on]\n" UH_NOTE
    "[Restart with 2on1]\n;hold=true\nmirror_copy ./sd/ /\nreboot hekate\n";

#define UH_JSON(note, hold, restart, stock, rstock, openpak, ropenpak, off, on, offh, onh, roff, ron, about) \
    "{\n  \"Note\": \"" note "\",\n  \"Hold A\": \"" hold "\",\n  \"restart to hekate\": \"" restart "\",\n" \
    "  \"Stock icons\": \"" stock "\",\n  \"Restart with Stock icons\": \"" rstock "\",\n" \
    "  \"OpenPak icons\": \"" openpak "\",\n  \"Restart with OpenPak icons\": \"" ropenpak "\",\n" \
    "  \"2on1 off\": \"" off "\",\n  \"2on1 on\": \"" on "\",\n  \"Off\": \"" offh "\",\n  \"On\": \"" onh "\",\n" \
    "  \"Restart without 2on1\": \"" roff "\",\n  \"Restart with 2on1\": \"" ron "\",\n" \
    "  \"Switch 2on1 without the installer.\": \"" about "\"\n}\n"

static const struct { const char *file, *json; } UH_LANG[] = {
    {"de", UH_JSON("Hinweis", "A halten", "Neustart nach Hekate", "Original-Icons", "Neustart mit Original-Icons",
                   "OpenPak-Icons", "Neustart mit OpenPak-Icons", "2on1 ausschalten", "2on1 einschalten", "Aus", "An",
                   "Neustart ohne 2on1", "Neustart mit 2on1", "2on1 ohne den Installer umschalten.")},
    {"ja", UH_JSON("注意", "A長押し", "hekateへ再起動", "標準アイコン", "標準アイコンで再起動",
                   "OpenPak アイコン", "OpenPak アイコンで再起動", "2on1 オフ", "2on1 オン", "オフ", "オン",
                   "2on1 なしで再起動", "2on1 ありで再起動", "インストーラーなしで 2on1 を切り替えます。")},
    {"zh-cn", UH_JSON("提示", "长按 A", "重启到 hekate", "原版图标", "使用原版图标重启",
                      "OpenPak 图标", "使用 OpenPak 图标重启", "关闭 2on1", "开启 2on1", "关闭", "开启",
                      "不带 2on1 重启", "带 2on1 重启", "不打开安装器即可切换 2on1。")},
};
