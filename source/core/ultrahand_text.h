// The Ultrahand package written after an install (see write_ultrahand in install.c): a quick switch
// for what is already built. Each choice swaps files and restarts to hekate, as HOME cannot reload
// its files while it runs. Names are English; Ultrahand picks the translation from lang/.
#define UH_HOME "atmosphere/contents/0100000000001000/romfs/lyt/ResidentMenu.szs"
#define UH_NOTE "[Note]\n;mode=table\n'Hold A' 'restart to hekate'\n\n"
#define UH_RELEASES "https://github.com/tiderunner/openpak-home/releases/latest/download"

static const char UH_HEAD[] =
    ";title=OpenPak HOME\n;creator=TideRuNNeR\n;version=%s\n;about=Switch the design without the installer.\n\n";

// Each empty section ends the submenu above it and titles the next one.
static const char UH_SETTINGS[] =
    "[Design]\n[*Settings]\n" UH_NOTE
    "[Status]\n;mode=table\nini_file ./state.ini\n'Design' = '{ini_file(s,power)}'\n\n"
    "[Turn design off]\n;hold=true\nmirror_delete ./sd/ /\nset-ini-val ./state.ini s power Off\nreboot hekate\n"
    "[Turn design on]\n;hold=true\nmirror_copy ./sd/ /\nset-ini-val ./state.ini s power On\nreboot hekate\n\n";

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
    "[Icons]\n[*Icon set]\n" UH_NOTE
    "[Status]\n;mode=table\nini_file ./state.ini\n'Active' = '{ini_file(s,icons)}'\n\n"
    UH_ICON("Stock icons", "stock.szs", "Original") UH_ICON("OpenPak icons", "openpak.szs", "OpenPak") "\n";

// Backups are only deleted here: restoring needs the installer (it completes the whole titles).
static const char UH_BACKUPS[] =
    "[Backups]\n[*Manage backups]\n"
    "[Note]\n;mode=table\n'Hold A' = 'delete'\n\n"
    "[*Delete a backup]\n;hold=true\nfile_source /switch/OpenPak-Home/backups/*/\ndelete {file_source}\nrefresh\n"
    "[Delete all backups]\n;hold=true\ndelete /switch/OpenPak-Home/backups/\n\n";

static const char UH_INFO[] =
    "[Info]\n[*Status info]\n"
    "[Status]\n;mode=table\nini_file ./state.ini\n'Design' = '{ini_file(s,power)}'\n'Icons' = '{ini_file(s,icons)}'\n"
    "'Version' = '{package_version}'\n'Firmware' = '{hos_version}'\n\n";

// version.txt of the newest release is compared with the version that wrote this package.
// Arguments: version, version, the installer's path.
static const char UH_UPDATE[] =
    "[Update]\n[*Updates]\n"
    "[Check for update]\n"
    "try:\ndelete ./new/\ndownload " UH_RELEASES "/version.txt ./new/\npath_exists ./new/version.txt\n"
    "matching_txt_line ./new/version.txt %s\nset-footer 'Up to date'\n"
    "try:\npath_exists ./new/version.txt\nset-footer 'New version'\n"
    "try:\nset-footer 'No connection'\n"
    "[Download update]\n;hold=true\n"
    "try:\ndelete ./new/\ndownload " UH_RELEASES "/openpak-home.nro ./new/\npath_exists ./new/openpak-home.nro\n"
    "move ./new/openpak-home.nro '%s'\nset-footer 'Open the installer'\n"
    "try:\nset-footer 'No connection'\nforce_failure\n";

static const char *const UH_KEYS[] = {
    "Note", "Hold A", "restart to hekate", "Settings", "Turn design off", "Turn design on", "Icon set",
    "Stock icons", "OpenPak icons", "Updates", "Check for update", "Up to date", "New version",
    "No connection", "Download update", "Open the installer", "Switch the design without the installer.",
    "Design", "Status", "On", "Off", "Original", "Active", "Manage backups", "delete", "Delete a backup", "Delete all backups",
    "Status info", "Icons", "Backups", "Info",
};
#define UH_NKEYS (sizeof UH_KEYS / sizeof *UH_KEYS)

static const struct { const char *file, *text[UH_NKEYS]; } UH_LANG[] = {
    {"de", {"Hinweis", "A halten", "Neustart nach Hekate", "Einstellungen", "Design ausschalten",
            "Design einschalten", "Icon set", "Original-Icons", "OpenPak-Icons", "Updates", "Nach Update suchen",
            "Aktuell", "Neue Version", "Keine Verbindung", "Update herunterladen", "Installer öffnen",
            "Das Design ohne den Installer umschalten.",
            "Design", "Status", "An", "Aus", "Original", "Aktiv", "Manage backups", "löschen", "Backup löschen", "Alle Backups löschen",
            "Status info", "Icons", "Backups", "Info"}},
    {"ja", {"注意", "A長押し", "hekateへ再起動", "設定", "デザインをオフ", "デザインをオン", "アイコンセット",
            "標準アイコン", "OpenPak アイコン", "アップデート", "アップデートを確認", "最新です",
            "新しいバージョン", "接続できません", "アップデートをダウンロード", "インストーラーを開く",
            "インストーラーなしでデザインを切り替えます。",
            "デザイン", "状態", "オン", "オフ", "標準", "使用中", "バックアップ管理", "削除", "バックアップを削除", "すべてのバックアップを削除",
            "ステータス情報", "アイコン", "バックアップ", "情報"}},
    {"zh-cn", {"提示", "长按 A", "重启到 hekate", "设置", "关闭设计", "开启设计", "图标组", "原版图标",
               "OpenPak 图标", "更新", "检查更新", "已是最新", "有新版本", "无法连接", "下载更新", "打开安装器",
               "不打开安装器即可切换设计。",
               "设计", "状态", "开启", "关闭", "原版", "当前", "备份管理", "删除", "删除一个备份", "删除所有备份",
               "状态信息", "图标", "备份", "信息"}},
};
