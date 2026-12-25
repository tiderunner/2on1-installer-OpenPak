// The Ultrahand package written after an install (see write_ultrahand in install.c): a quick switch
// for what is already built. Each choice swaps files and restarts to hekate, as HOME cannot reload
// its files while it runs. Names are English; Ultrahand picks the translation from lang/.
#define UH_HOME "atmosphere/contents/0100000000001000/romfs/lyt/ResidentMenu.szs"
#define UH_NOTE "[Note]\n;mode=table\n'Hold A' 'restart to hekate'\n\n"
#define UH_RELEASES "https://github.com/tiderunner/2on1-installer-OpenPak/releases/latest/download"

static const char UH_HEAD[] =
    ";title=2on1 UI\n;creator=TideRuNNeR\n;version=%s\n;about=Switch 2on1 without the installer.\n\n";

// Each empty section ends the submenu above it and titles the next one.
static const char UH_SETTINGS[] =
    "[2on1]\n[*2on1 Settings]\n" UH_NOTE
    "[Status]\n;mode=table\nini_file ./state.ini\n'2on1' = '{ini_file(s,power)}'\n\n"
    "[Turn 2on1 off]\n;hold=true\nmirror_delete ./sd/ /\nset-ini-val ./state.ini s power Off\nreboot hekate\n"
    "[Turn 2on1 on]\n;hold=true\nmirror_copy ./sd/ /\nset-ini-val ./state.ini s power On\nreboot hekate\n\n";

// Only when both pictures of HOME were built (OpenPak is set up). While 2on1 is off, only the kept
// copy changes.
#define UH_ICON(title, file, value) \
    "[" title "]\n;hold=true\n" \
    "try:\npath_exists /" UH_HOME "\n" \
    "copy ./icons/" file " /" UH_HOME "\n" \
    "copy ./icons/" file " ./sd/" UH_HOME "\n" \
    "set-ini-val ./state.ini s icons " value "\n" \
    "reboot hekate\n" \
    "try:\ncopy ./icons/" file " ./sd/" UH_HOME "\nset-ini-val ./state.ini s icons " value "\nreboot hekate\n"

static const char UH_ICONS[] =
    "[Icons]\n[*2on1 Icons]\n" UH_NOTE
    "[Status]\n;mode=table\nini_file ./state.ini\n'Active' = '{ini_file(s,icons)}'\n\n"
    UH_ICON("Stock icons", "stock.szs", "Original") UH_ICON("OpenPak icons", "openpak.szs", "OpenPak") "\n";

// Backups are only deleted here: restoring needs the installer (it completes the whole titles).
static const char UH_BACKUPS[] =
    "[Backups]\n[*2on1 Backups]\n"
    "[Note]\n;mode=table\n'Hold A' = 'delete'\n\n"
    "[*Delete a backup]\n;hold=true\nfile_source /switch/2on1/backups/*/\ndelete {file_source}\nrefresh\n"
    "[Delete all backups]\n;hold=true\ndelete /switch/2on1/backups/\n\n";

static const char UH_INFO[] =
    "[Info]\n[*2on1 Info]\n"
    "[Status]\n;mode=table\nini_file ./state.ini\n'2on1' = '{ini_file(s,power)}'\n'Icons' = '{ini_file(s,icons)}'\n"
    "'Version' = '{package_version}'\n'Firmware' = '{hos_version}'\n\n";

// version.txt of the newest release is compared with the version that wrote this package.
// Arguments: version, version, the installer's path.
static const char UH_UPDATE[] =
    "[Update]\n[*2on1 Update]\n"
    "[Check for update]\n"
    "try:\ndelete ./new/\ndownload " UH_RELEASES "/version.txt ./new/\npath_exists ./new/version.txt\n"
    "matching_txt_line ./new/version.txt %s\nset-footer 'Up to date'\n"
    "try:\npath_exists ./new/version.txt\nset-footer 'New version'\n"
    "try:\nset-footer 'No connection'\n"
    "[Download update]\n;hold=true\n"
    "try:\ndelete ./new/\ndownload " UH_RELEASES "/2on1-installer.nro ./new/\npath_exists ./new/2on1-installer.nro\n"
    "move ./new/2on1-installer.nro '%s'\nset-footer 'Open the installer'\n"
    "try:\nset-footer 'No connection'\nforce_failure\n";

static const char *const UH_KEYS[] = {
    "Note", "Hold A", "restart to hekate", "2on1 Settings", "Turn 2on1 off", "Turn 2on1 on", "2on1 Icons",
    "Stock icons", "OpenPak icons", "2on1 Update", "Check for update", "Up to date", "New version",
    "No connection", "Download update", "Open the installer", "Switch 2on1 without the installer.",
    "Status", "On", "Off", "Original", "Active", "2on1 Backups", "delete", "Delete a backup", "Delete all backups",
    "2on1 Info", "Icons", "Backups", "Info",
};
#define UH_NKEYS (sizeof UH_KEYS / sizeof *UH_KEYS)

static const struct { const char *file, *text[UH_NKEYS]; } UH_LANG[] = {
    {"de", {"Hinweis", "A halten", "Neustart nach Hekate", "2on1 Einstellungen", "2on1 ausschalten",
            "2on1 einschalten", "2on1 Icons", "Original-Icons", "OpenPak-Icons", "2on1 Update", "Nach Update suchen",
            "Aktuell", "Neue Version", "Keine Verbindung", "Update herunterladen", "Installer öffnen",
            "2on1 ohne den Installer umschalten.",
            "Status", "An", "Aus", "Original", "Aktiv", "2on1 Backups", "löschen", "Backup löschen", "Alle Backups löschen",
            "2on1 Info", "Icons", "Backups", "Info"}},
    {"ja", {"注意", "A長押し", "hekateへ再起動", "2on1 設定", "2on1 をオフ", "2on1 をオン", "2on1 アイコン",
            "標準アイコン", "OpenPak アイコン", "2on1 アップデート", "アップデートを確認", "最新です",
            "新しいバージョン", "接続できません", "アップデートをダウンロード", "インストーラーを開く",
            "インストーラーなしで 2on1 を切り替えます。",
            "状態", "オン", "オフ", "標準", "使用中", "2on1 バックアップ", "削除", "バックアップを削除", "すべてのバックアップを削除",
            "2on1 情報", "アイコン", "バックアップ", "情報"}},
    {"zh-cn", {"提示", "长按 A", "重启到 hekate", "2on1 设置", "关闭 2on1", "开启 2on1", "2on1 图标", "原版图标",
               "OpenPak 图标", "2on1 更新", "检查更新", "已是最新", "有新版本", "无法连接", "下载更新", "打开安装器",
               "不打开安装器即可切换 2on1。",
               "状态", "开启", "关闭", "原版", "当前", "2on1 备份", "删除", "删除一个备份", "删除所有备份",
               "2on1 信息", "图标", "备份", "信息"}},
};
