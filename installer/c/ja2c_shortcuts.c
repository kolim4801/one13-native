#if !defined(_WIN32) && !defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#endif

#if defined(_WIN32)
#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shlobj.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

#include "ja2c_install.h"
#include "ja2c_json.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
static const GUID JA2_CLSID_ShellLink = {0x00021401,0,0,{0xC0,0,0,0,0,0,0,0x46}};
static const GUID JA2_IID_IShellLinkA = {0x000214EE,0,0,{0xC0,0,0,0,0,0,0,0x46}};
static const GUID JA2_IID_IPersistFile = {0x0000010b,0,0,{0xC0,0,0,0,0,0,0,0x46}};

typedef HRESULT (WINAPI *pCoInitialize_t)(LPVOID);
typedef void (WINAPI *pCoUninitialize_t)(void);
typedef HRESULT (WINAPI *pCoCreateInstance_t)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID*);
typedef HRESULT (WINAPI *pSHGetFolderPathA_t)(HWND, int, HANDLE, DWORD, LPSTR);

static bool get_win_folder(int csidl, char* out, size_t outsz) {
    HMODULE sh = LoadLibraryA("shell32.dll");
    if (!sh) return false;
    pSHGetFolderPathA_t fn = NULL;
    FARPROC fp = GetProcAddress(sh, "SHGetFolderPathA");
    void* vp = (void*)fp;
    memcpy(&fn, &vp, sizeof(fn));
    char tmp[MAX_PATH] = "";
    bool ok = fn && SUCCEEDED(fn(NULL, csidl, NULL, 0, tmp)) && tmp[0];
    FreeLibrary(sh);
    if (ok) snprintf(out, outsz, "%s", tmp);
    return ok;
}

static bool create_win_lnk(const char* lnk_path, const char* target, const char* args, const char* wd, const char* desc) {
    HMODULE ole = LoadLibraryA("ole32.dll");
    if (!ole) return false;
    pCoInitialize_t pCoInit = NULL; pCoUninitialize_t pCoUninit = NULL; pCoCreateInstance_t pCoCreate = NULL;
    FARPROC fp1 = GetProcAddress(ole, "CoInitialize"); void* vp1 = (void*)fp1; memcpy(&pCoInit, &vp1, sizeof(pCoInit));
    FARPROC fp2 = GetProcAddress(ole, "CoUninitialize"); void* vp2 = (void*)fp2; memcpy(&pCoUninit, &vp2, sizeof(pCoUninit));
    FARPROC fp3 = GetProcAddress(ole, "CoCreateInstance"); void* vp3 = (void*)fp3; memcpy(&pCoCreate, &vp3, sizeof(pCoCreate));
    if (!pCoInit || !pCoUninit || !pCoCreate) { FreeLibrary(ole); return false; }

    bool ok = false;
    HRESULT hr = pCoInit(NULL);
    bool need_uninit = SUCCEEDED(hr);
    IShellLinkA* psl = NULL;
    if (SUCCEEDED(pCoCreate(&JA2_CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, &JA2_IID_IShellLinkA, (void**)&psl)) && psl) {
        IShellLinkA_SetPath(psl, target);
        if (args && args[0]) IShellLinkA_SetArguments(psl, args);
        if (wd && wd[0]) IShellLinkA_SetWorkingDirectory(psl, wd);
        if (desc && desc[0]) IShellLinkA_SetDescription(psl, desc);
        IPersistFile* ppf = NULL;
        if (SUCCEEDED(IShellLinkA_QueryInterface(psl, &JA2_IID_IPersistFile, (void**)&ppf)) && ppf) {
            WCHAR wpath[MAX_PATH];
            if (MultiByteToWideChar(CP_ACP, 0, lnk_path, -1, wpath, MAX_PATH) > 0) {
                ok = SUCCEEDED(IPersistFile_Save(ppf, wpath, TRUE));
            }
            IPersistFile_Release(ppf);
        }
        IShellLinkA_Release(psl);
    }
    if (need_uninit) pCoUninit();
    FreeLibrary(ole);
    return ok;
}
#endif

static void sc_sb_putc(Ja2StrBuf* sb, char c) {
    ja2c_sb_append_n(sb, &c, 1);
}
#if !defined(_WIN32)
static bool write_script_exec(const char* path, const char* content) {
    char par[JA2C_MAX_PATH];
    ja2c_parent_dir(par, sizeof(par), path);
    if (par[0] && !ja2c_mkdir_p(par)) return false;
    if (!ja2c_write_file_atomic(path, content, strlen(content))) return false;
    chmod(path, 0755);
    return true;
}
static void sb_append_sh_sq(Ja2StrBuf* sb, const char* s) {
    sc_sb_putc(sb, '\'');
    for (; *s; s++) {
        if (*s == '\'') ja2c_sb_append(sb, "'\\''");
        else sc_sb_putc(sb, *s);
    }
    sc_sb_putc(sb, '\'');
}
#if !defined(__APPLE__)
static void sb_append_desktop_exec_val(Ja2StrBuf* sb, const char* s) {
    sc_sb_putc(sb, '"');
    for (; *s; s++) {
        if (*s == '\\') ja2c_sb_append(sb, "\\\\\\\\");
        else if (*s == '"') ja2c_sb_append(sb, "\\\\\"");
        else if (*s == '$') ja2c_sb_append(sb, "\\\\$");
        else if (*s == '`') ja2c_sb_append(sb, "\\\\`");
        else if (*s == '%') ja2c_sb_append(sb, "%%");
        else sc_sb_putc(sb, *s);
    }
    sc_sb_putc(sb, '"');
}
#endif
#else
static void win_slashes(char* s) {
    for (; *s; s++) if (*s == '/') *s = '\\';
}
static void sb_append_bat_str(Ja2StrBuf* sb, const char* s) {
    for (; *s; s++) {
        if (*s == '/') sc_sb_putc(sb, '\\');
        else if (*s == '%') ja2c_sb_append(sb, "%%");
        else sc_sb_putc(sb, *s);
    }
}
#endif

static bool is_safe_sc_name(const char* s) {
    if (!s || !s[0] || strcmp(s, ".") == 0 || strcmp(s, "..") == 0 || strlen(s) >= 64 || strstr(s, "..")) return false;
    for (size_t i = 0; s[i]; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c < 0x20 || c == 0x7f || c == '/' || c == '\\' || c == ':') return false;
    }
    return true;
}

bool ja2c_write_platform_shortcuts(const Ja2InstallOpts* opts, const char* lang, char* err, size_t errsz) {
    if (!opts || !opts->prefix[0]) return false;
    if (opts->name[0] && !is_safe_sc_name(opts->name)) {
        if (err && errsz) snprintf(err, errsz, "Invalid --name: %s", opts->name);
        return false;
    }
    if (opts->dry_run) return true;
    const char* eff_lang = (lang && lang[0]) ? lang : "en";

    char canon_prefix[JA2C_MAX_PATH];
    if (!ja2c_canonical_dir(opts->prefix, canon_prefix, sizeof(canon_prefix))) {
        snprintf(canon_prefix, sizeof(canon_prefix), "%s", opts->prefix);
    }

#if defined(_WIN32)
    char game[JA2C_MAX_PATH], bin_d[JA2C_MAX_PATH], gui_exe[JA2C_MAX_PATH], eng_exe[JA2C_MAX_PATH];
    ja2c_path_join(game, sizeof(game), canon_prefix, "game");
    ja2c_mkdir_p(game);
    ja2c_path_join(bin_d, sizeof(bin_d), canon_prefix, "bin");
    ja2c_path_join(gui_exe, sizeof(gui_exe), bin_d, "ja2-campaign-gui.exe");
    char ename[32]; snprintf(ename, sizeof(ename), "ja2-%s.exe", eff_lang);
    ja2c_path_join(eng_exe, sizeof(eng_exe), bin_d, ename);

    char play_bat[JA2C_MAX_PATH], camp_bat[JA2C_MAX_PATH], launch_bat[JA2C_MAX_PATH], game_launch_bat[JA2C_MAX_PATH];
    ja2c_path_join(play_bat, sizeof(play_bat), canon_prefix, "Play Jagged Alliance 2.bat");
    ja2c_path_join(camp_bat, sizeof(camp_bat), canon_prefix, "JA2 Campaigns.bat");
    ja2c_path_join(launch_bat, sizeof(launch_bat), canon_prefix, "JA2 Launcher.bat");
    ja2c_path_join(game_launch_bat, sizeof(game_launch_bat), game, "JA2 Launcher.bat");

    win_slashes(game); win_slashes(bin_d); win_slashes(gui_exe); win_slashes(eng_exe);
    win_slashes(play_bat); win_slashes(camp_bat); win_slashes(launch_bat); win_slashes(game_launch_bat);

    bool use_gui = ja2c_file_exists(gui_exe);
    const char* target = use_gui ? gui_exe : eng_exe;

    Ja2StrBuf play_sb = {0}, lbat_sb = {0};
    ja2c_sb_append(&play_sb, "@echo off\r\ncd /d \"");
    sb_append_bat_str(&play_sb, game);
    ja2c_sb_append(&play_sb, "\" || exit /b 1\r\n\"");
    sb_append_bat_str(&play_sb, target);
    ja2c_sb_append(&play_sb, "\"");
    if (use_gui) {
        ja2c_sb_append(&play_sb, " --auto-launch --game-dir \"");
        sb_append_bat_str(&play_sb, game);
        ja2c_sb_append(&play_sb, "\" --bin-dir \"");
        sb_append_bat_str(&play_sb, bin_d);
        ja2c_sb_append(&play_sb, "\" --lang ");
        ja2c_sb_append(&play_sb, eff_lang);
    }
    ja2c_sb_append(&play_sb, " %*\r\n");

    ja2c_sb_append(&lbat_sb, "@echo off\r\ncd /d \"");
    sb_append_bat_str(&lbat_sb, game);
    ja2c_sb_append(&lbat_sb, "\" || exit /b 1\r\n\"");
    sb_append_bat_str(&lbat_sb, target);
    ja2c_sb_append(&lbat_sb, "\"");
    if (use_gui) {
        ja2c_sb_append(&lbat_sb, " --launcher --game-dir \"");
        sb_append_bat_str(&lbat_sb, game);
        ja2c_sb_append(&lbat_sb, "\" --bin-dir \"");
        sb_append_bat_str(&lbat_sb, bin_d);
        ja2c_sb_append(&lbat_sb, "\" --lang ");
        ja2c_sb_append(&lbat_sb, eff_lang);
    }
    ja2c_sb_append(&lbat_sb, " %*\r\n");

    if (!ja2c_write_file_atomic(play_bat, play_sb.data, play_sb.len)) {
        if (err && errsz) snprintf(err, errsz, "Cannot write %s", play_bat);
        ja2c_sb_free(&play_sb); ja2c_sb_free(&lbat_sb); return false;
    }
    ja2c_write_file_atomic(camp_bat, lbat_sb.data, lbat_sb.len);
    ja2c_write_file_atomic(launch_bat, lbat_sb.data, lbat_sb.len);
    ja2c_write_file_atomic(game_launch_bat, lbat_sb.data, lbat_sb.len);

    if (!opts->no_shortcuts) {
        char args[8192] = "", launch_args[8192] = "";
        if (use_gui) {
            snprintf(args, sizeof(args), "--auto-launch --game-dir \"%s\" --bin-dir \"%s\" --lang %s", game, bin_d, eff_lang);
            snprintf(launch_args, sizeof(launch_args), "--launcher --game-dir \"%s\" --bin-dir \"%s\" --lang %s", game, bin_d, eff_lang);
        }
        char desk[JA2C_MAX_PATH], sm[JA2C_MAX_PATH];
        if (get_win_folder(CSIDL_DESKTOPDIRECTORY, desk, sizeof(desk))) {
            win_slashes(desk);
            char d_lnk[JA2C_MAX_PATH];
            ja2c_path_join(d_lnk, sizeof(d_lnk), desk, "Jagged Alliance 2 Native Port.lnk");
            win_slashes(d_lnk);
            if (!create_win_lnk(d_lnk, target, args, game, "Jagged Alliance 2 Native Port")) {
                char d_bat[JA2C_MAX_PATH];
                ja2c_path_join(d_bat, sizeof(d_bat), desk, "Play Jagged Alliance 2.bat");
                win_slashes(d_bat);
                ja2c_write_file_atomic(d_bat, play_sb.data, play_sb.len);
            }
        }
        if (get_win_folder(CSIDL_PROGRAMS, sm, sizeof(sm))) {
            win_slashes(sm);
            char sm_sub[JA2C_MAX_PATH], s_lnk[JA2C_MAX_PATH];
            ja2c_path_join(sm_sub, sizeof(sm_sub), sm, "Jagged Alliance 2 Native Port");
            win_slashes(sm_sub);
            ja2c_mkdir_p(sm_sub);
            ja2c_path_join(s_lnk, sizeof(s_lnk), sm_sub, "Jagged Alliance 2 Native Port.lnk");
            win_slashes(s_lnk);
            create_win_lnk(s_lnk, target, args, game, "Jagged Alliance 2 Native Port");
            char l_lnk[JA2C_MAX_PATH];
            ja2c_path_join(l_lnk, sizeof(l_lnk), sm_sub, "Jagged Alliance 2 Launcher.lnk");
            win_slashes(l_lnk);
            create_win_lnk(l_lnk, target, launch_args, game, "Jagged Alliance 2 Launcher & Settings");
        }
    }
    ja2c_sb_free(&play_sb); ja2c_sb_free(&lbat_sb);
    return true;
#else
    char play_sh[JA2C_MAX_PATH], camp_sh[JA2C_MAX_PATH], launcher_sh[JA2C_MAX_PATH], game_launcher_sh[JA2C_MAX_PATH], game_dir[JA2C_MAX_PATH];
    ja2c_path_join(game_dir, sizeof(game_dir), canon_prefix, "game");
    ja2c_mkdir_p(game_dir);

    ja2c_path_join(play_sh, sizeof(play_sh), canon_prefix, "play-ja2");
    ja2c_path_join(camp_sh, sizeof(camp_sh), canon_prefix, "ja2-campaigns");
    ja2c_path_join(launcher_sh, sizeof(launcher_sh), canon_prefix, "ja2-launcher");
    ja2c_path_join(game_launcher_sh, sizeof(game_launcher_sh), game_dir, "ja2-launcher");

    Ja2StrBuf sb;
    ja2c_sb_init(&sb);
    ja2c_sb_append(&sb, "#!/bin/sh\nset -e\nprefix=");
    sb_append_sh_sq(&sb, canon_prefix);
    ja2c_sb_append(&sb, "\ngame=\"$prefix/game\"\nbin=\"$prefix/bin\"\n"
        "export LD_LIBRARY_PATH=\"$prefix/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}\"\nlang=");
    sb_append_sh_sq(&sb, eff_lang);
    ja2c_sb_append(&sb,
        "\nif [ -f \"$game/.ja2n-launch-lang\" ]; then read -r lang < \"$game/.ja2n-launch-lang\" || true; fi\n"
        "cd \"$game\" || exit 1\n"
        "case \"${1:-}\" in -psn_*) shift ;; esac\n"
        "if [ \"$#\" -eq 0 ]; then\n"
        "  if [ -x \"$bin/ja2-campaign-gui\" ]; then\n"
        "    exec \"$bin/ja2-campaign-gui\" --auto-launch --game-dir \"$game\" --bin-dir \"$bin\" --lang \"$lang\"\n"
        "  elif [ -x \"$bin/ja2n-campaign\" ]; then\n"
        "    exec \"$bin/ja2n-campaign\" --game-dir \"$game\" --bin-dir \"$bin\" --lang \"$lang\" --select\n"
        "  fi\n"
        "elif [ \"${1:-}\" = \"--launcher\" ]; then\n"
        "  shift\n"
        "  if [ -x \"$bin/ja2-campaign-gui\" ]; then\n"
        "    exec \"$bin/ja2-campaign-gui\" --launcher --game-dir \"$game\" --bin-dir \"$bin\" --lang \"$lang\" \"$@\"\n"
        "  else\n"
        "    exec \"$bin/ja2n-campaign\" --launcher --game-dir \"$game\" --bin-dir \"$bin\" --lang \"$lang\" \"$@\"\n"
        "  fi\n"
        "fi\n"
        "exec \"$bin/ja2-$lang\" \"$@\"\n");
    if (!write_script_exec(play_sh, sb.data ? sb.data : "")) {
        if (err && errsz) snprintf(err, errsz, "Cannot write %s", play_sh);
        ja2c_sb_free(&sb);
        return false;
    }

    ja2c_sb_free(&sb); ja2c_sb_init(&sb);
    ja2c_sb_append(&sb, "#!/bin/sh\nprefix=");
    sb_append_sh_sq(&sb, canon_prefix);
    ja2c_sb_append(&sb, "\ngame=\"$prefix/game\"\nbin=\"$prefix/bin\"\n"
        "export LD_LIBRARY_PATH=\"$prefix/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}\"\nlang=");
    sb_append_sh_sq(&sb, eff_lang);
    ja2c_sb_append(&sb,
        "\nif [ -f \"$game/.ja2n-launch-lang\" ]; then read -r lang < \"$game/.ja2n-launch-lang\" || true; fi\n"
        "cd \"$game\" || exit 1\n"
        "case \"${1:-}\" in -psn_*) shift ;; esac\n"
        "if [ -x \"$bin/ja2-campaign-gui\" ]; then\n"
        "  exec \"$bin/ja2-campaign-gui\" --launcher --game-dir \"$game\" --bin-dir \"$bin\" --lang \"$lang\" \"$@\"\n"
        "fi\n"
        "exec \"$bin/ja2n-campaign\" --launcher --game-dir \"$game\" --bin-dir \"$bin\" --lang \"$lang\" \"$@\"\n");
    write_script_exec(launcher_sh, sb.data ? sb.data : "");
    write_script_exec(game_launcher_sh, sb.data ? sb.data : "");
    write_script_exec(camp_sh, sb.data ? sb.data : "");

    if (opts->vim1s) {
        char vsh[JA2C_MAX_PATH];
        ja2c_path_join(vsh, sizeof(vsh), canon_prefix, "launch.sh");
        ja2c_sb_free(&sb); ja2c_sb_init(&sb);
        ja2c_sb_append(&sb, "#!/bin/sh\nexec ");
        sb_append_sh_sq(&sb, play_sh);
        ja2c_sb_append(&sb, " \"$@\"\n");
        write_script_exec(vsh, sb.data ? sb.data : "");
    }

    if (!opts->no_launcher && !opts->no_shortcuts && opts->bindir[0]) {
        char wrap[JA2C_MAX_PATH];
        ja2c_path_join(wrap, sizeof(wrap), opts->bindir, opts->name[0] ? opts->name : "ja2-native-port");
        ja2c_sb_free(&sb); ja2c_sb_init(&sb);
        ja2c_sb_append(&sb, "#!/bin/sh\nexec ");
        sb_append_sh_sq(&sb, play_sh);
        ja2c_sb_append(&sb, " \"$@\"\n");
        write_script_exec(wrap, sb.data ? sb.data : "");
    }

#if defined(__APPLE__)
    if (!opts->no_launcher && !opts->no_shortcuts) {
        char home[JA2C_MAX_PATH], app_base[JA2C_MAX_PATH], macos_d[JA2C_MAX_PATH], lbin[JA2C_MAX_PATH], plist[JA2C_MAX_PATH];
        if (ja2c_home_dir(home, sizeof(home))) {
            ja2c_path_join(app_base, sizeof(app_base), home, "Applications/Jagged Alliance 2 Native Port.app");
            ja2c_path_join(macos_d, sizeof(macos_d), app_base, "Contents/MacOS");
            ja2c_path_join(lbin, sizeof(lbin), macos_d, "launch");
            ja2c_path_join(plist, sizeof(plist), app_base, "Contents/Info.plist");
            ja2c_sb_free(&sb); ja2c_sb_init(&sb);
            ja2c_sb_append(&sb, "#!/bin/sh\nexport PATH=\"/opt/homebrew/bin:/usr/local/bin:$PATH\"\nexec ");
            sb_append_sh_sq(&sb, play_sh);
            ja2c_sb_append(&sb, " \"$@\"\n");
            write_script_exec(lbin, sb.data ? sb.data : "");
            const char* pl = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                "<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">\n"
                "<plist version=\"1.0\"><dict>\n"
                "<key>CFBundleName</key><string>Jagged Alliance 2 Native Port</string>\n"
                "<key>CFBundleExecutable</key><string>launch</string>\n"
                "<key>CFBundleIdentifier</key><string>dev.goodoldgames.ja2native</string>\n"
                "<key>CFBundlePackageType</key><string>APPL</string>\n"
                "<key>NSHighResolutionCapable</key><true/>\n</dict></plist>\n";
            ja2c_write_file_atomic(plist, pl, strlen(pl));
        }
    }
#else
    if (!opts->no_launcher && !opts->no_shortcuts && opts->appdir[0]) {
        char dfile[JA2C_MAX_PATH], dname[JA2C_MAX_PATH], icon_dst[JA2C_MAX_PATH], home[JA2C_MAX_PATH];
        snprintf(dname, sizeof(dname), "%s.desktop", opts->name[0] ? opts->name : "ja2-native-port");
        ja2c_path_join(dfile, sizeof(dfile), opts->appdir, dname);
        icon_dst[0] = '\0';
        char icon_src[JA2C_MAX_PATH];
        ja2c_path_join(icon_src, sizeof(icon_src), opts->pkg_root, "installer/icon/ja2n.svg");
        if (!ja2c_file_exists(icon_src)) ja2c_path_join(icon_src, sizeof(icon_src), opts->pkg_root, "icon/ja2n.svg");
        if (ja2c_file_exists(icon_src) && ja2c_home_dir(home, sizeof(home))) {
            char icondir[JA2C_MAX_PATH];
            ja2c_path_join(icondir, sizeof(icondir), home, ".local/share/icons/hicolor/scalable/apps");
            ja2c_mkdir_p(icondir);
            ja2c_path_join(icon_dst, sizeof(icon_dst), icondir, "ja2-native-port.svg");
            ja2c_copy_file_atomic(icon_src, icon_dst);
        }
        ja2c_sb_free(&sb); ja2c_sb_init(&sb);
        ja2c_sb_append(&sb,
            "[Desktop Entry]\nType=Application\nName=Jagged Alliance 2 Native Port\n"
            "Comment=Unofficial native JA2 v1.13 port (requires your own copy of Jagged Alliance 2)\nExec=");
        sb_append_desktop_exec_val(&sb, play_sh);
        ja2c_sb_append(&sb, "\n");
        if (icon_dst[0]) {
            ja2c_sb_append(&sb, "Icon=");
            ja2c_sb_append(&sb, icon_dst);
            ja2c_sb_append(&sb, "\n");
        }
        ja2c_sb_append(&sb, "Terminal=false\nCategories=Game;StrategyGame;\nActions=ControllerMapping;InputSettings;CampaignLauncher;\n\n[Desktop Action ControllerMapping]\nName=Controller Mapping\nExec=");
        sb_append_desktop_exec_val(&sb, play_sh);
        ja2c_sb_append(&sb, " --pad-mapper\n\n[Desktop Action InputSettings]\nName=Input Settings\nExec=");
        sb_append_desktop_exec_val(&sb, play_sh);
        ja2c_sb_append(&sb, " --input-settings\n\n[Desktop Action CampaignLauncher]\nName=JA2 Launcher & Settings\nExec=");
        sb_append_desktop_exec_val(&sb, launcher_sh);
        ja2c_sb_append(&sb, "\n");
        ja2c_mkdir_p(opts->appdir);
        ja2c_write_file_atomic(dfile, sb.data ? sb.data : "", sb.len);
    }
#endif
    ja2c_sb_free(&sb);
    return true;
#endif
}

bool ja2c_remove_platform_shortcuts(const Ja2InstallOpts* opts) {
    if (!opts) return false;
    if (opts->name[0] && !is_safe_sc_name(opts->name)) return false;
#if defined(_WIN32)
    char desk[JA2C_MAX_PATH], sm[JA2C_MAX_PATH], p[JA2C_MAX_PATH];
    if (get_win_folder(CSIDL_DESKTOPDIRECTORY, desk, sizeof(desk))) {
        ja2c_path_join(p, sizeof(p), desk, "Jagged Alliance 2 Native Port.lnk"); remove(p);
        ja2c_path_join(p, sizeof(p), desk, "Play Jagged Alliance 2.bat"); remove(p);
    }
    if (get_win_folder(CSIDL_PROGRAMS, sm, sizeof(sm))) {
        ja2c_path_join(p, sizeof(p), sm, "Jagged Alliance 2 Native Port.lnk"); remove(p);
        ja2c_path_join(p, sizeof(p), sm, "Jagged Alliance 2 Native Port"); ja2c_remove_tree(p);
    }
#else
    char p[JA2C_MAX_PATH], dname[JA2C_MAX_PATH];
    if (opts->bindir[0]) {
        ja2c_path_join(p, sizeof(p), opts->bindir, opts->name[0] ? opts->name : "ja2-native-port");
        remove(p);
    }
    if (opts->appdir[0]) {
        snprintf(dname, sizeof(dname), "%s.desktop", opts->name[0] ? opts->name : "ja2-native-port");
        ja2c_path_join(p, sizeof(p), opts->appdir, dname);
        remove(p);
    }
#if defined(__APPLE__)
    char home[JA2C_MAX_PATH];
    if (ja2c_home_dir(home, sizeof(home))) {
        ja2c_path_join(p, sizeof(p), home, "Applications/Jagged Alliance 2 Native Port.app");
        ja2c_remove_tree(p);
    }
#endif
#endif
    return true;
}

bool ja2c_launch_installed_prefix(const char* prefix_dir, char* err, size_t errsz) {
    if (!prefix_dir || !prefix_dir[0]) return false;
    char canon_p[JA2C_MAX_PATH];
    const char* eff_p = ja2c_canonical_dir(prefix_dir, canon_p, sizeof(canon_p)) ? canon_p : prefix_dir;
    char rec_path[JA2C_MAX_PATH];
    ja2c_path_join(rec_path, sizeof(rec_path), eff_p, ".ja2n-install.json");
    Ja2Json* rec = ja2_json_parse_file(rec_path, err, errsz);
    if (!rec) {
        if (err && errsz && !err[0]) snprintf(err, errsz, "Install receipt (.ja2n-install.json) missing in %s", eff_p);
        return false;
    }
    char lang[16];
    snprintf(lang, sizeof(lang), "%s", ja2_json_str(rec, "lang", "en"));
    ja2_json_free(rec);

    char game[JA2C_MAX_PATH], bin_d[JA2C_MAX_PATH], gui_exe[JA2C_MAX_PATH], eng_exe[JA2C_MAX_PATH], ename[64];
    ja2c_path_join(game, sizeof(game), eff_p, "game");
    ja2c_path_join(bin_d, sizeof(bin_d), eff_p, "bin");
#if defined(_WIN32)
    ja2c_path_join(gui_exe, sizeof(gui_exe), bin_d, "ja2-campaign-gui.exe");
    snprintf(ename, sizeof(ename), "ja2-%s.exe", lang);
    ja2c_path_join(eng_exe, sizeof(eng_exe), bin_d, ename);
    const char* exe = ja2c_file_exists(gui_exe) ? gui_exe : eng_exe;
    if (!ja2c_file_exists(exe)) {
        if (err && errsz) snprintf(err, errsz, "Launcher executable not found: %s", exe);
        return false;
    }
    char cmd[3072];
    snprintf(cmd, sizeof(cmd), "\"%s\" --game-dir \"%s\" --bin-dir \"%s\" --lang %s", exe, game, bin_d, lang);
    STARTUPINFOA si; PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof(si)); si.cb = sizeof(si);
    memset(&pi, 0, sizeof(pi));
    if (!CreateProcessA(exe, cmd, NULL, NULL, FALSE, 0, NULL, game, &si, &pi)) {
        if (err && errsz) snprintf(err, errsz, "Failed to launch %s", exe);
        return false;
    }
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    return true;
#else
    ja2c_path_join(gui_exe, sizeof(gui_exe), bin_d, "ja2-campaign-gui");
    snprintf(ename, sizeof(ename), "ja2-%s", lang);
    ja2c_path_join(eng_exe, sizeof(eng_exe), bin_d, ename);
    const char* exe = ja2c_file_exists(gui_exe) ? gui_exe : eng_exe;
    if (!ja2c_file_exists(exe)) {
        if (err && errsz) snprintf(err, errsz, "Launcher executable not found: %s", exe);
        return false;
    }
    pid_t pid = fork();
    if (pid < 0) {
        if (err && errsz) snprintf(err, errsz, "fork failed");
        return false;
    }
    if (pid == 0) {
        setsid();
        if (chdir(game) != 0) _exit(127);
        const char* argv[] = {exe, "--game-dir", game, "--bin-dir", bin_d, "--lang", lang, NULL};
        execv(exe, (char* const*)argv);
        _exit(127);
    }
    return true;
#endif
}
