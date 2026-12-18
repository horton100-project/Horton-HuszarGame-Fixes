/* 1848 indito nyelvvalasztoval - Copyright (c) 2026 Szilvasi David, MIT License.
   A "Nyelv\<nyelv>\Data" mappa fajljait a jatek Data mappajaba masolja,
   angol nyelvnel a gettext forditast (locale\en) is bekapcsolja,
   majd elinditja az 1848_ablakos.exe-t. */
#include <windows.h>
#include <wchar.h>

#define ID_HU 101
#define ID_EN 102

static wchar_t g_dir[MAX_PATH];
static HFONT g_big, g_small;

static void path(wchar_t *out, const wchar_t *rel)
{
    swprintf(out, MAX_PATH, L"%ls\\%ls", g_dir, rel);
}

static BOOL copy_dir(const wchar_t *src_rel, const wchar_t *dst_rel)
{
    wchar_t pat[MAX_PATH], src[MAX_PATH], dst[MAX_PATH], s[MAX_PATH], d[MAX_PATH];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    BOOL ok = TRUE;
    path(src, src_rel);
    path(dst, dst_rel);
    swprintf(pat, MAX_PATH, L"%ls\\*", src);
    h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return FALSE;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        swprintf(s, MAX_PATH, L"%ls\\%ls", src, fd.cFileName);
        swprintf(d, MAX_PATH, L"%ls\\%ls", dst, fd.cFileName);
        SetFileAttributesW(d, FILE_ATTRIBUTE_NORMAL);
        if (!CopyFileW(s, d, FALSE)) ok = FALSE;
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return ok;
}

static BOOL exists(const wchar_t *rel)
{
    wchar_t p[MAX_PATH];
    path(p, rel);
    return GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES;
}

/* Elso valtaskor elmentjuk az eredeti (angol) fajlokat a Nyelv\en mappaba,
   hogy kesobb vissza lehessen valtani. */
static void backup_english(void)
{
    wchar_t pat[MAX_PATH], src[MAX_PATH], dst[MAX_PATH], dir[MAX_PATH];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    path(dir, L"Nyelv"); CreateDirectoryW(dir, NULL);
    path(dir, L"Nyelv\\en"); CreateDirectoryW(dir, NULL);
    path(dir, L"Nyelv\\en\\Data"); CreateDirectoryW(dir, NULL);
    if (!exists(L"Nyelv\\en\\default.mo") && exists(L"locale\\en\\LC_MESSAGES\\default.mo")) {
        path(src, L"locale\\en\\LC_MESSAGES\\default.mo");
        path(dst, L"Nyelv\\en\\default.mo");
        CopyFileW(src, dst, TRUE);
    }
    path(pat, L"Nyelv\\hu\\Data\\*");
    h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        swprintf(src, MAX_PATH, L"%ls\\Data\\%ls", g_dir, fd.cFileName);
        swprintf(dst, MAX_PATH, L"%ls\\Nyelv\\en\\Data\\%ls", g_dir, fd.cFileName);
        CopyFileW(src, dst, TRUE);   /* csak ha meg nincs mentve */
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

static BOOL set_language(BOOL english)
{
    wchar_t mo[MAX_PATH], src[MAX_PATH], dir[MAX_PATH];
    BOOL ok = TRUE;
    backup_english();
    if (exists(english ? L"Nyelv\\en\\Data" : L"Nyelv\\hu\\Data"))
        ok = copy_dir(english ? L"Nyelv\\en\\Data" : L"Nyelv\\hu\\Data", L"Data");
    path(mo, L"locale\\en\\LC_MESSAGES\\default.mo");
    if (english) {
        if (!exists(L"Nyelv\\en\\default.mo")) return ok;
        path(dir, L"locale"); CreateDirectoryW(dir, NULL);
        path(dir, L"locale\\en"); CreateDirectoryW(dir, NULL);
        path(dir, L"locale\\en\\LC_MESSAGES"); CreateDirectoryW(dir, NULL);
        path(src, L"Nyelv\\en\\default.mo");
        if (!CopyFileW(src, mo, FALSE)) ok = FALSE;
    } else {
        if (!exists(L"Nyelv\\en\\default.mo")) return FALSE; /* ne veszitsuk el az angol forditast */
        SetFileAttributesW(mo, FILE_ATTRIBUTE_NORMAL);
        DeleteFileW(mo);
        if (GetFileAttributesW(mo) != INVALID_FILE_ATTRIBUTES) ok = FALSE;
    }
    return ok;
}

static void start_game(HWND w, BOOL english)
{
    wchar_t exe[MAX_PATH], ini[MAX_PATH];
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;

    if (!set_language(english)) {
        MessageBoxW(w, english
            ? L"Could not switch the language files. Is the game still running?"
            : L"Nem sikerült átállítani a nyelvi fájlokat. Fut még a játék?",
            L"1848", MB_OK | MB_ICONERROR);
        return;
    }
    path(ini, L"nyelv.ini");
    WritePrivateProfileStringW(L"1848", L"nyelv", english ? L"en" : L"hu", ini);

    path(exe, L"1848_ablakos.exe");
    ZeroMemory(&si, sizeof si);
    si.cb = sizeof si;
    if (!CreateProcessW(exe, NULL, NULL, NULL, FALSE, 0, NULL, g_dir, &si, &pi)) {
        MessageBoxW(w, L"Nem sikerült elindítani a játékot (1848_ablakos.exe).", L"1848", MB_OK | MB_ICONERROR);
        return;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    DestroyWindow(w);
}

static LRESULT CALLBACK wndproc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_CREATE: {
        HWND t, b1, b2;
        wchar_t ini[MAX_PATH], last[8];
        HINSTANCE hi = ((CREATESTRUCTW *)lp)->hInstance;
        t = CreateWindowW(L"STATIC", L"Válassz nyelvet  /  Choose language",
                          WS_CHILD | WS_VISIBLE | SS_CENTER, 10, 18, 380, 24, w, NULL, hi, NULL);
        b1 = CreateWindowW(L"BUTTON", L"Magyar", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                           30, 60, 160, 60, w, (HMENU)ID_HU, hi, NULL);
        b2 = CreateWindowW(L"BUTTON", L"English", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                           210, 60, 160, 60, w, (HMENU)ID_EN, hi, NULL);
        SendMessageW(t, WM_SETFONT, (WPARAM)g_small, TRUE);
        SendMessageW(b1, WM_SETFONT, (WPARAM)g_big, TRUE);
        SendMessageW(b2, WM_SETFONT, (WPARAM)g_big, TRUE);
        path(ini, L"nyelv.ini");
        GetPrivateProfileStringW(L"1848", L"nyelv", L"hu", last, 8, ini);
        SetFocus(lstrcmpW(last, L"en") ? b1 : b2);
        SendMessageW(lstrcmpW(last, L"en") ? b1 : b2, BM_SETSTYLE, BS_DEFPUSHBUTTON, TRUE);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == ID_HU || LOWORD(wp) == ID_EN) start_game(w, LOWORD(wp) == ID_EN);
        else if (LOWORD(wp) == IDCANCEL) DestroyWindow(w);
        return 0;
    case WM_CTLCOLORSTATIC:
        SetBkMode((HDC)wp, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

int WINAPI wWinMain(HINSTANCE hi, HINSTANCE hp, LPWSTR cmd, int show)
{
    WNDCLASSW wc;
    HWND w;
    MSG msg;
    RECT r = { 0, 0, 400, 140 };
    wchar_t *p;
    (void)hp;

    GetModuleFileNameW(NULL, g_dir, MAX_PATH);
    p = wcsrchr(g_dir, L'\\');
    if (p) *p = 0;

    /* parancssorbol is valaszthato: /hu vagy /en (pl. parancsikonhoz) */
    if (cmd && (wcsstr(cmd, L"/hu") || wcsstr(cmd, L"/en"))) {
        g_big = g_small = NULL;
        start_game(NULL, wcsstr(cmd, L"/en") != NULL);
        return 0;
    }

    g_big = CreateFontW(-26, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Times New Roman");
    g_small = CreateFontW(-17, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");

    ZeroMemory(&wc, sizeof wc);
    wc.lpfnWndProc = wndproc;
    wc.hInstance = hi;
    wc.hIcon = LoadIconW(hi, MAKEINTRESOURCEW(1));
    wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"Inditas1848";
    RegisterClassW(&wc);

    AdjustWindowRect(&r, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU, FALSE);
    w = CreateWindowW(L"Inditas1848", L"1848", WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
                      (GetSystemMetrics(SM_CXSCREEN) - (r.right - r.left)) / 2,
                      (GetSystemMetrics(SM_CYSCREEN) - (r.bottom - r.top)) / 2,
                      r.right - r.left, r.bottom - r.top, NULL, NULL, hi, NULL);
    ShowWindow(w, show);
    UpdateWindow(w);
    while (GetMessageW(&msg, NULL, 0, 0)) {
        if (!IsDialogMessageW(w, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    return 0;
}
