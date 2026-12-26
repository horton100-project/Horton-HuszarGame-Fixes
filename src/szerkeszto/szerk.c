/* Huszar Games mentesszerkeszto (Pro Libertate, Hunyadi hadai, 1848) - ablakos program. Copyright (c) 2026 Szilvasi David, MIT License. UTF-8 */
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <gdiplus.h>
#include <shlobj.h>
#include <stdio.h>
#include <wchar.h>
#include "mag.h"
#include "../hadjarat/csomag.h"

#define NEV L"Huszár Games mentésszerkesztő"
#define REG_ L"Software\\Horton-Mentesszerkeszto"
#define BIZT L"szerkeszto-masolatok"
#define UT 1024
#define MAXJ 16
#define MAXM 1000

enum { K_JATEK = 100, K_TALLOZ, K_MENTES, K_FRISS, K_FUL, K_SL, K_VL, K_MAX, K_MOR, K_KESZ, K_TAP, K_ELL, K_TELE, K_BEALL,
       K_VAROS, K_MELLE, K_X, K_Y, K_IDE, K_HALIFAX, K_GAZDA, K_ATAD, K_KESZLET, K_KBEALL, K_MENT, K_MASKENT, K_VISSZA, K_ALLAPOT, K_INFO, K_RMENT, K_RKAMP, K_TERKEP, K_ZBE, K_ZKI, K_ORSEGEK, K_UJSEREG, K_UJEGYS, K_SZERKSER, K_TORSEREG, K_HCIM, K_HUJ, K_HADAT, K_HEXP, K_HIMP, K_HTOR, K_P = 200 };
#define WM_JATEK (WM_APP + 1)
#define WM_KESZ  (WM_APP + 2)

static HINSTANCE gI; static HWND gW, gFul; static HFONT gF, gFv, gFt; static int gDpi = 96;
static HWND hw[400];
static wchar_t gJ[MAXJ][UT]; static int gJdb, gJa = -1;                  /* jatekmappak */
static struct { wchar_t ut[UT]; FILETIME t; } *gM; static int gMdb;      /* mentesek */
static wchar_t gNyitva[UT];                                             /* a megnyitott fajl */
static int *gA; static MENTES m; static int gVan, gMod, gTolt;
static wchar_t *gVarosNev[2][200], *gTabNev[2][520]; static int gVar[2][200][2], gVanVar[2], gVarDb[2]; static unsigned char *gTer[2];
static int gKamp;                                                         /* 1: a kampanyokat mutatjuk, nem a menteseket */
static int gK = J_PL;                                                     /* a kivalasztott jatek fajtaja */
static int gRend[2] = { -1, -1 };
static COLORREF gSzin = 0;

static int S(int x) { return MulDiv(x, gDpi, 96); }
static const wchar_t *oldal(int o)
{
    if (m.jatek == J_HUN) return o ? L"Oszmánok" : L"Magyarország";
    if (m.jatek == J_1848) return o ? L"Ausztria" : L"Magyarország";
    return m.fajta == 3 ? (o ? L"Nagy-Britannia" : L"Amerika") : (o ? L"Ausztria" : L"Magyarország");
}
static void allapot(int jo, const wchar_t *f, ...)
{
    wchar_t b[1500]; va_list v; va_start(v, f); _vsnwprintf(b, 1499, f, v); b[1499] = 0; va_end(v);
    gSzin = jo ? RGB(27, 122, 52) : RGB(179, 38, 30);
    SetWindowTextW(hw[K_ALLAPOT], b); InvalidateRect(hw[K_ALLAPOT], NULL, TRUE);
}
static int uzenet(UINT t, const wchar_t *f, ...)
{
    wchar_t b[2500]; va_list v; va_start(v, f); _vsnwprintf(b, 2499, f, v); b[2499] = 0; va_end(v);
    return MessageBoxW(gW, b, NEV, t);
}
/* mentes (.sav), a jatek sajat kampanya (Data\kampanyNN.dat) vagy a hivatalos szerkesztovel keszult kampany (campaigns\*.cp2, *.cp3) */
enum { F_MENTES, F_GYARI, F_SAJAT };
static int fajl_fajta(const wchar_t *f)
{
    const wchar_t *n = wcsrchr(f, L'\\'); size_t l; n = n ? n + 1 : f; l = wcslen(n);
    if (l < 5) return F_MENTES;
    if (!_wcsnicmp(n, L"kampany", 7) && !lstrcmpiW(n + l - 4, L".dat")) return F_GYARI;
    return !_wcsnicmp(n + l - 4, L".cp", 3) ? F_SAJAT : F_MENTES;
}
static void cim(void)
{
    wchar_t b[UT + 80]; const wchar_t *n = wcsrchr(gNyitva, L'\\');
    if (gVan) _snwprintf(b, UT + 79, L"%ls%ls – %ls", gMod ? L"*" : L"", n ? n + 1 : gNyitva, NEV); else wcscpy(b, NEV);
    SetWindowTextW(gW, b);
    EnableWindow(hw[K_MENT], gVan && gMod); EnableWindow(hw[K_MASKENT], gVan && fajl_fajta(gNyitva) != F_GYARI);
}
static void modosult(void) { gMod = 1; cim(); }

/* ---------------------------------------------------------------- fajlok */
static void *beolvas(const wchar_t *f, DWORD *n)
{
    HANDLE h = CreateFileW(f, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL); char *b = NULL; DWORD k;
    if (h == INVALID_HANDLE_VALUE) return NULL;
    *n = GetFileSize(h, NULL);
    if (*n != INVALID_FILE_SIZE && *n < 32u << 20 && (b = calloc(1, *n + 8)) != NULL && (!ReadFile(h, b, *n, &k, NULL) || k != *n)) { free(b); b = NULL; }
    CloseHandle(h); return b;
}
static int letezik(const wchar_t *f) { return GetFileAttributesW(f) != INVALID_FILE_ATTRIBUTES; }
static int kiir(const wchar_t *f, const void *b, DWORD n)         /* elobb ideiglenes fajlba, aztan csere */
{
    wchar_t t[UT + 8]; HANDLE h; DWORD k = 0; int ok;
    _snwprintf(t, UT + 7, L"%ls.uj", f);
    h = CreateFileW(t, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    ok = WriteFile(h, b, n, &k, NULL) && k == n; if (!CloseHandle(h)) ok = 0;
    if (ok && letezik(f)) SetFileAttributesW(f, FILE_ATTRIBUTE_NORMAL);       /* irasvedett is lehet */
    if (ok) ok = MoveFileExW(t, f, MOVEFILE_REPLACE_EXISTING);
    if (!ok) { k = GetLastError(); DeleteFileW(t); SetLastError(k); }
    return ok;
}
static const wchar_t *const EXE[] = { L"Libertate.exe", L"Hunyadi.exe", L"1848.exe", L"SzHarc.exe" };
static int fajta_mappa(const wchar_t *d)        /* -1: nem jatekmappa */
{
    wchar_t f[UT + 40]; int i;
    _snwprintf(f, UT + 39, L"%ls\\Data", d); if (!letezik(f)) return -1;
    for (i = 0; i < 4; i++) { _snwprintf(f, UT + 39, L"%ls\\%ls", d, EXE[i]); if (letezik(f)) return i < 2 ? i : J_1848; }
    return -1;
}
static int jatekmappa(const wchar_t *d) { return fajta_mappa(d) >= 0; }
/* Program Files alol a Windows a VirtualStore-ba teritheti a jatek menteseit */
static int virtualis(const wchar_t *jatek, wchar_t *ki)
{
    wchar_t a[MAX_PATH];
    if (jatek[1] != L':' || FAILED(SHGetFolderPathW(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, a))) return 0;
    _snwprintf(ki, UT - 1, L"%ls\\VirtualStore%ls\\Save", a, jatek + 2); ki[UT - 1] = 0;
    return letezik(ki);
}

/* ---------------------------------------------------------------- beallitasok */
static void reg_ir(const wchar_t *n, const wchar_t *v) { HKEY k; if (!RegCreateKeyExW(HKEY_CURRENT_USER, REG_, 0, NULL, 0, KEY_WRITE, NULL, &k, NULL)) { RegSetValueExW(k, n, 0, REG_SZ, (BYTE *)v, (DWORD)(wcslen(v) + 1) * 2); RegCloseKey(k); } }
static int reg_olvas(HKEY gy, const wchar_t *k, const wchar_t *n, wchar_t *v)
{ HKEY h; DWORD t, d = (UT - 1) * 2; int r; v[0] = 0; if (RegOpenKeyExW(gy, k, 0, KEY_READ | KEY_WOW64_32KEY, &h)) return 0; memset(v, 0, UT * 2); r = !RegQueryValueExW(h, n, NULL, &t, (BYTE *)v, &d) && t == REG_SZ && v[0]; RegCloseKey(h); return r; }
static void jatekok_ment(void)
{ int i; wchar_t n[20]; for (i = 0; i < MAXJ; i++) { swprintf(n, 20, L"Jatek%d", i); reg_ir(n, i < gJdb ? gJ[i] : L""); } if (gJa >= 0) reg_ir(L"UtolsoJatek", gJ[gJa]); }

static int jatek_fel(const wchar_t *d)
{
    int i; wchar_t u[UT]; size_t h;
    lstrcpynW(u, d, UT); h = wcslen(u); while (h > 3 && u[h - 1] == L'\\') u[--h] = 0;
    for (i = 0; i < gJdb; i++) if (!lstrcmpiW(gJ[i], u)) return i;
    if (gJdb == MAXJ || !jatekmappa(u)) return -1;
    wcscpy(gJ[gJdb], u); ComboBox_AddString(hw[K_JATEK], u);
    return gJdb++;
}

/* ---- hatterben futo kereses */
typedef struct EL { struct EL *k; int m; wchar_t u[UT]; } EL;
static DWORD WINAPI kereso(void *p)
{
    static const wchar_t *const ki[] = { L".", L"..", L"Windows", L"Windows.old", L"$Recycle.Bin", L"System Volume Information", L"AppData", L"WindowsApps", L"Recovery", L"node_modules", L".git" };
    EL *e, *v = NULL, *u; wchar_t g[] = L"C:\\", x[UT]; DWORD l = GetLogicalDrives(), t = GetTickCount(); unsigned i; (void)p; e = NULL;
    for (i = 2; i < 26; i++) { g[0] = (wchar_t)(L'A' + i); if ((l >> i & 1) && GetDriveTypeW(g) == DRIVE_FIXED && (u = calloc(1, sizeof *u))) { wcscpy(u->u, g); u->u[2] = 0; if (v) v->k = u; else e = u; v = u; } }
    while (e) {
        WIN32_FIND_DATAW d; HANDLE h; u = e;
        if (GetTickCount() - t < 25000) {
            if (jatekmappa(e->u)) { wchar_t *c = _wcsdup(e->u); if (c) PostMessageW(gW, WM_JATEK, 0, (LPARAM)c); }
            _snwprintf(x, UT - 1, L"%ls\\*", e->u); x[UT - 1] = 0;
            if (e->m < 5 && (h = FindFirstFileW(x, &d)) != INVALID_HANDLE_VALUE) {
                do {
                    EL *n; if (!(d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || (d.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) continue;
                    for (i = 0; i < sizeof ki / sizeof *ki && lstrcmpiW(ki[i], d.cFileName); i++) ;
                    if (i < sizeof ki / sizeof *ki || wcslen(e->u) + wcslen(d.cFileName) > UT - 20 || !(n = calloc(1, sizeof *n))) continue;
                    swprintf(n->u, UT, L"%ls\\%ls", e->u, d.cFileName); n->m = e->m + 1; v->k = n; v = n;
                } while (FindNextFileW(h, &d));
                FindClose(h);
            }
        }
        e = e->k; free(u);
    }
    PostMessageW(gW, WM_KESZ, 0, 0); return 0;
}
static void keres(void) { DWORD id; HANDLE h = CreateThread(NULL, 0, kereso, NULL, 0, &id); if (h) { CloseHandle(h); if (!gVan) allapot(1, L"Keresem a játékot a gépen, ez pár másodperc…"); } }

/* ---------------------------------------------------------------- nevek, terkep */
static int sorok(const wchar_t *f, wchar_t **t, int max)
{
    DWORD n; char *b = beolvas(f, &n), *p, *q; int i = 0;
    if (!b) return 0;
    for (p = b; *p && i < max; p = q) {
        wchar_t w[200]; int k; q = p + strcspn(p, "\r\n"); k = MultiByteToWideChar(1250, 0, p, (int)(q - p), w, 199); w[k] = 0;
        while (k && w[k - 1] == L' ') w[--k] = 0;
        for (k = 0; w[k]; k++) if (w[k] == L'@') w[k] = L'ő';
        if (k > 3 && !wcscmp(w + k - 4, L"Ern$")) w[k - 1] = L'ő';             /* elirva a jatek magyar nevlistajaban */
        t[i++] = _wcsdup(w); if (*q == '\r') q++; if (*q == '\n') q++;
    }
    free(b); return i;
}
static void nevek_tisztit(void)
{
    int f, i;
    for (f = 0; f < 2; f++) {
        for (i = 0; i < 200; i++) { free(gVarosNev[f][i]); gVarosNev[f][i] = NULL; }
        for (i = 0; i < 520; i++) { free(gTabNev[f][i]); gTabNev[f][i] = NULL; }
        free(gTer[f]); gTer[f] = NULL; gVanVar[f] = 0; gVarDb[f] = 0;
    }
}
/* a varosok koordinatai: rekordonkent az elso ket egesz az x es y */
static void varosok_be(int f, const wchar_t *u, int db, int rek, int eleje)
{
    DWORD n; int *b = beolvas(u, &n), i;
    if (!b) return;
    if (n >= (DWORD)(4 * (eleje + rek * db))) { for (i = 0; i < db; i++) { gVar[f][i][0] = b[eleje + rek * i]; gVar[f][i][1] = b[eleje + rek * i + 1]; } gVanVar[f] = 1; gVarDb[f] = db; }
    free(b);
}
/* mezonkent egy bajt: 4 magas hegy, 5 viz */
static void terep_be(int f, const wchar_t *u, int mezok) { DWORD n; if ((gTer[f] = beolvas(u, &n)) != NULL && n != (DWORD)mezok + 1) { free(gTer[f]); gTer[f] = NULL; } }
static void fajtak_be(const wchar_t *j);
static void nevek_be(const wchar_t *j)
{
    int f; wchar_t u[UT + 40];
    nevek_tisztit(); gK = fajta_mappa(j); if (gK < 0) gK = J_PL;
    fajtak_be(j);
    if (gK == J_HUN) {                         /* egy hadszinter; a tabornoknev vezetek- es keresztnevlistaja */
        swprintf(u, UT + 40, L"%ls\\Data\\varnev2.dat", j); sorok(u, gVarosNev[0], 200);
        swprintf(u, UT + 40, L"%ls\\Data\\tab_nevek21.dat", j); sorok(u, gTabNev[0], 520);
        swprintf(u, UT + 40, L"%ls\\Data\\tab_nevek22.dat", j); sorok(u, gTabNev[1], 520);
        swprintf(u, UT + 40, L"%ls\\Data\\varos2.dat", j); varosok_be(0, u, 136, 31, 0);
        swprintf(u, UT + 40, L"%ls\\Data\\Terep2.dat", j); terep_be(0, u, 57 * 46);
        return;
    }
    if (gK == J_1848) {
        swprintf(u, UT + 40, L"%ls\\Data\\varnev1.dat", j); sorok(u, gVarosNev[0], 200);
        swprintf(u, UT + 40, L"%ls\\Data\\Tab_nevek1.dat", j); sorok(u, gTabNev[0], 520);
        swprintf(u, UT + 40, L"%ls\\Data\\varos10.dat", j); varosok_be(0, u, 75, 19, 0);
        swprintf(u, UT + 40, L"%ls\\Data\\terep1.dat", j); terep_be(0, u, 63 * 36);
        return;
    }
    for (f = 0; f < 2; f++) {
        int db = f ? 70 : 175, mz = f ? 47 * 109 : 93 * 49;
        swprintf(u, UT + 40, L"%ls\\Data\\varnev%d.dat", j, f + 2); sorok(u, gVarosNev[f], 200);
        swprintf(u, UT + 40, L"%ls\\Data\\Tab_nevek%d.dat", j, f + 2); sorok(u, gTabNev[f], 420);
        swprintf(u, UT + 40, L"%ls\\Data\\varos%d.dat", j, f + 2); varosok_be(f, u, db, 29, 0);
        swprintf(u, UT + 40, L"%ls\\Data\\Terep%d.dat", j, f + 2);
        terep_be(f, u, mz);
    }
}
#define FX (m.jatek == J_PL ? m.fajta - 2 : 0)
#define PLM (m.jatek == J_PL)
static int sajat_szam(const wchar_t *f);
#define VAROSOK (PLM || (m.jatek == J_1848 && sajat_szam(gNyitva)))      /* atirhato-e a varosok gazdaja */
static const wchar_t *varosnev(int i) { static wchar_t b[40]; if (gVarosNev[FX][i] && gVarosNev[FX][i][0]) return gVarosNev[FX][i]; swprintf(b, 40, L"%d. város", i + 1); return b; }
static const wchar_t *tabnev(int o, int t)
{
    static wchar_t b[420]; int k;
    if (m.jatek == J_HUN) {
        k = o * 300 + t - 1;                   /* 300 magyar, utana 200 oszman nev */
        if (t >= 1 && t <= (o ? 200 : 300) && gTabNev[0][k] && gTabNev[0][k][0]) { _snwprintf(b, 419, L"%ls %ls", gTabNev[0][k], gTabNev[1][k] ? gTabNev[1][k] : L""); return b; }
    } else {
        int elso = m.jatek == J_1848 ? 42 : 100, db = !o ? elso : m.jatek == J_1848 ? 60 : 100;      /* 1848: 42 magyar, utana 60 osztrak es orosz nev */
        k = ((o ? elso : 0) + t - 1) * 2;
        if (t >= 1 && t <= db && k + 1 < 520 && gTabNev[FX][k] && gTabNev[FX][k][0]) { _snwprintf(b, 419, L"%ls %ls", gTabNev[FX][k], gTabNev[FX][k + 1] ? gTabNev[FX][k + 1] : L""); return b; }
    }
    swprintf(b, 40, L"Kinevezett tiszt (%d)", t); return b;
}
static const int (*var(void))[2] { return gVanVar[FX] ? (const int (*)[2])gVar[FX] : NULL; }
static void hely(const SEREG *s, wchar_t *b)
{
    int i;
    if (s->y < 0) { wcscpy(b, L"hajón, úton"); return; }
    if (gVanVar[FX]) {
        int db = m.V < gVarDb[FX] ? m.V : gVarDb[FX];
        for (i = 0; i < db; i++) if (gVar[FX][i][0] == s->x && gVar[FX][i][1] == s->y) { swprintf(b, 300, L"%ls  (%d;%d)", varosnev(i), s->x, s->y); return; }
        for (i = 0; i < db; i++) if (m_szomszed(s->x, s->y, gVar[FX][i][0], gVar[FX][i][1])) { swprintf(b, 300, L"%ls mellett  (%d;%d)", varosnev(i), s->x, s->y); return; }
    }
    swprintf(b, 300, L"%d;%d", s->x, s->y);
}

/* ---------------------------------------------------------------- kiiras az ablakra */
static const struct { int k, max; const wchar_t *n; } PENZ[7] = { { 5, 9999999, L"Pénz" }, { 6, 999999, L"Újonc" }, { 8, 999999, L"Puska" }, { 10, 999999, L"Ló" }, { 11, 9999, L"Ágyú" }, { 7, 99999, L"Befolyás" }, { 4, 100, L"Lelkesedés" } };
/* melyik penz/keszlet mezo letezik az adott jatekban */
static int penz_van(int k)
{
    if (!gVan || m.jatek == J_PL) return 1;
    if (m.jatek == J_HUN) return k == 0 || k == 1 || k == 5 || k == 6;
    return k == 6 && fajl_fajta(gNyitva) != F_GYARI;       /* 1848: csak a lelkesedes; uj jateknal azt a jatek maga allitja be */
}
static void lszam(HWND l, int s, int o, int v) { wchar_t b[20]; swprintf(b, 20, L"%d", v); ListView_SetItemText(l, s, o, b); }
static void sereg_sor(int r, int o, int i)
{
    SEREG s; wchar_t b[420]; HWND l = hw[K_SL];
    m_sereg(&m, o, i, &s); _snwprintf(b, 419, L"%ls%ls", tabnev(o, s.tab), s.or ? L"  (várőrség)" : L""); ListView_SetItemText(l, r, 0, b);
    ListView_SetItemText(l, r, 1, (wchar_t *)oldal(o)); hely(&s, b); ListView_SetItemText(l, r, 2, b);
    lszam(l, r, 3, s.letsz[1]); lszam(l, r, 4, s.letsz[0]); lszam(l, r, 5, s.letsz[2]); lszam(l, r, 6, s.mor); lszam(l, r, 7, s.kesz); lszam(l, r, 8, s.tap); lszam(l, r, 9, s.ell);
}
static void varos_sor(int r, int i)
{
    wchar_t b[60]; HWND l = hw[K_VL]; const int *v = m.a + m.C + m.f->RV * i; int g = v[0];
    ListView_SetItemText(l, r, 0, (wchar_t *)varosnev(i)); if (gVanVar[FX]) swprintf(b, 60, L"%d;%d", gVar[FX][i][0], gVar[FX][i][1]); else wcscpy(b, L"–");
    ListView_SetItemText(l, r, 1, b); ListView_SetItemText(l, r, 2, (wchar_t *)(g == 1 || g == 2 ? oldal(g - 1) : L"–")); if (PLM) lszam(l, r, 3, v[16]); else ListView_SetItemText(l, r, 3, L"");
}
static void kitolt(void)
{
    int o, i, r = 0, k; LVITEMW it = { 0 }; wchar_t b[300]; HWND c = hw[K_VAROS];
    static const wchar_t *const ho[] = { L"január", L"február", L"március", L"április", L"május", L"június", L"július", L"augusztus", L"szeptember", L"október", L"november", L"december" };
    gTolt = 1;
    for (o = 0; o < 2; o++) { SetWindowTextW(hw[K_P + 50 + o], oldal(o)); for (k = 0; k < 7; k++) if (penz_van(k)) SetDlgItemInt(gW, K_P + o * 10 + k, m.a[m.S[o] + PENZ[k].k], TRUE); else SetDlgItemText(gW, K_P + o * 10 + k, L""); }
    SetWindowTextW(hw[K_P + 82], m.jatek == J_1848 ? (penz_van(6) ? L"Nemzeti lelkesedés" : L"") : L"Pénz és készletek");
    SetWindowTextW(hw[K_P + 45], PLM && fajl_fajta(gNyitva) == F_GYARI ? L"Befolyás ×2" : PENZ[5].n);      /* a jatek indulaskor megduplazza */
    for (o = 0; o < 2; o++) if (!penz_van(6)) SetWindowTextW(hw[K_P + 50 + o], L"");
    if (!VAROSOK && TabCtrl_GetItemCount(gFul) == 3) { if (TabCtrl_GetCurSel(gFul) == 2) TabCtrl_SetCurSel(gFul, 0); TabCtrl_DeleteItem(gFul, 2); }
    if (VAROSOK && TabCtrl_GetItemCount(gFul) == 2) { TCITEMW t = { 0 }; t.mask = TCIF_TEXT; t.pszText = L"Városok"; TabCtrl_InsertItem(gFul, 2, &t); }
    k = m.a[m.datum + 1]; if (k >= 1 && k <= 12) { swprintf(b, 300, L"%d. %ls %d. hete", m.a[m.datum], ho[k - 1], m.a[m.datum + 2]); SetWindowTextW(hw[K_INFO], b); }
    gRend[0] = gRend[1] = -1;
    SendMessageW(hw[K_SL], WM_SETREDRAW, 0, 0); ListView_DeleteAllItems(hw[K_SL]); it.mask = LVIF_PARAM; 
    for (o = 0; o < 2; o++) for (i = 0; i < m.NA[o]; i++) { it.iItem = r; it.lParam = o << 16 | i; ListView_InsertItem(hw[K_SL], &it); sereg_sor(r++, o, i); }
    SendMessageW(hw[K_SL], WM_SETREDRAW, 1, 0);
    SendMessageW(hw[K_VL], WM_SETREDRAW, 0, 0); ListView_DeleteAllItems(hw[K_VL]);
    ListView_SetColumnWidth(hw[K_VL], 3, PLM ? S(90) : 0);
    if (VAROSOK) for (i = 0; i < m.V; i++) { it.iItem = i; it.lParam = i; ListView_InsertItem(hw[K_VL], &it); varos_sor(i, i); }
    SendMessageW(hw[K_VL], WM_SETREDRAW, 1, 0);
    ComboBox_ResetContent(c);
    if (gVanVar[FX]) for (i = 0; i < m.V; i++) { swprintf(b, 300, L"%ls  (%d;%d)", varosnev(i), gVar[FX][i][0], gVar[FX][i][1]); k = ComboBox_AddString(c, b); ComboBox_SetItemData(c, k, i); }
    ComboBox_SetCurSel(c, 0);
    ComboBox_ResetContent(hw[K_GAZDA]); ComboBox_AddString(hw[K_GAZDA], oldal(0)); ComboBox_AddString(hw[K_GAZDA], oldal(1)); ComboBox_SetCurSel(hw[K_GAZDA], 0);
    gTolt = 0;
}
static int gUjMod;                         /* 1: a kovetkezo kattintas a terkepen az uj sereg helye */
static void elrendez(int W, int Hh); static void terkep_be(void); static void terkep_rajz(void); static void terkep_kezdo(void); static void eredeti_tarol(void); static int gKo, gKi, gZ;
#define SZINTEK 4
static struct { int mod, x0, y0, ox, oy, hx, hy; } gH;    /* huzas a terkepen: 1 terkep, 2/4 sereg (meg nem mozdult), 3 sereg, 5 nem mozdithato */
static void latszik(void)
{
    int f = TabCtrl_GetCurSel(gFul), k;          /* 0 Seregek, 1 Terkep, 2 Varosok */
    if (f == 1) terkep_be();
    for (k = K_SL; k <= K_KBEALL; k++) if (hw[k]) { int v = k == K_VL || k >= K_GAZDA; ShowWindow(hw[k], (k == K_SL ? f == 0 : v ? f == 2 : f < 2) ? SW_SHOW : SW_HIDE); EnableWindow(hw[k], gVan); }
    for (k = K_P + 60; k < K_P + 80; k++) if (hw[k]) ShowWindow(hw[k], (k >= K_P + 72 ? f == 2 : f < 2) ? SW_SHOW : SW_HIDE);
    { static const int mv[] = { K_P + 65, K_P + 66, K_P + 67, K_VAROS, K_MELLE, K_X, K_Y, K_IDE }; if (f == 1) for (k = 0; k < 8; k++) ShowWindow(hw[mv[k]], SW_HIDE); }      /* a terkepen egerrel megy */
    for (k = K_UJSEREG; k <= K_TORSEREG; k++) { ShowWindow(hw[k], f < 2 ? SW_SHOW : SW_HIDE); EnableWindow(hw[k], gVan); }
    if (f == 2 && !PLM) { ShowWindow(hw[K_P + 73], SW_HIDE); ShowWindow(hw[K_KESZLET], SW_HIDE); ShowWindow(hw[K_KBEALL], SW_HIDE); }
    { int h = gKamp && gK == J_1848 && gJa >= 0; ShowWindow(hw[K_P + 82], h ? SW_HIDE : SW_SHOW); ShowWindow(hw[K_P + 50], h ? SW_HIDE : SW_SHOW); ShowWindow(hw[K_P + 51], h ? SW_HIDE : SW_SHOW); }
    { int h = gKamp && gK == J_1848 && gJa >= 0, sz = gVan && sajat_szam(gNyitva); for (k = K_HCIM; k <= K_HTOR; k++) ShowWindow(hw[k], h ? SW_SHOW : SW_HIDE); EnableWindow(hw[K_HADAT], sz); EnableWindow(hw[K_HEXP], sz); EnableWindow(hw[K_HTOR], sz); }
    if (f != 1) gUjMod = 0;
    for (k = K_TERKEP; k <= K_ORSEGEK; k++) { ShowWindow(hw[k], f == 1 ? SW_SHOW : SW_HIDE); EnableWindow(hw[k], gVan && !(k == K_ZBE && gZ == 0) && !(k == K_ZKI && gZ == SZINTEK - 1)); }
    for (k = K_P; k < K_P + 20; k++) if (hw[k]) EnableWindow(hw[k], gVan);
    for (k = 0; k < 7; k++) { int v = penz_van(k) ? SW_SHOW : SW_HIDE; ShowWindow(hw[K_P + 40 + k], v); ShowWindow(hw[K_P + k], v); ShowWindow(hw[K_P + 10 + k], v); }
    ShowWindow(hw[K_HALIFAX], f == 0 && gVan && PLM && m.fajta == 3 ? SW_SHOW : SW_HIDE);
    { RECT r; GetClientRect(gW, &r); if (r.right > 0) elrendez(r.right, r.bottom); }
}

/* ---------------------------------------------------------------- megnyitas, mentes */
static int ment(const wchar_t *hova);
static void hini(int n, const wchar_t *k, wchar_t *b, int max); static int hvan(int n); static int hvarosok(int szam, int *a, int n); static void hut(int f, int n, wchar_t *u); static void varos_menu(int c); static int varos_atad(int c, int uj, const wchar_t **miert);
static int szabad(void)             /* elveszhet-e a mostani modositas? */
{
    int v; if (!gVan || !gMod) return 1;
    v = uzenet(MB_YESNOCANCEL | MB_ICONQUESTION, L"Módosítottál, de még nem mentetted el.\n\nElmentsem most?");
    return v == IDYES ? ment(gNyitva) : v == IDNO;
}
static void bezar(void) { gVan = gMod = 0; gUjMod = 0; gKo = -1; gH.mod = 0; free(gA); gA = NULL; gNyitva[0] = 0; gTolt = 1; ListView_DeleteAllItems(hw[K_SL]); ListView_DeleteAllItems(hw[K_VL]); SetWindowTextW(hw[K_INFO], L""); gTolt = 0; cim(); latszik(); }
static int nyit(const wchar_t *f)
{
    DWORD n; int *a = beolvas(f, &n), r; MENTES u; const wchar_t *nv = wcsrchr(f, L'\\'); nv = nv ? nv + 1 : f;
    if (!a) { bezar(); allapot(0, L"Nem tudom beolvasni: %ls", nv); return 0; }
    r = n % 4 ? M_NEM : m_ertelmez(&u, a, (int)(n / 4));
    if (r != M_OK) {
        free(a); bezar();
        if (fajl_fajta(f) != F_MENTES) allapot(0, L"%ls: ezt a kampányfájlt nem ismerem fel, nem nyúlok hozzá.", nv);
        else allapot(0, r == M_CSATA ? L"%ls: csata közben készült mentés, ezt nem lehet szerkeszteni." : r == M_OSSZEG ? L"%ls: sérült mentés, nem nyúlok hozzá." : L"%ls: ezt a mentést nem ismerem fel (Pro Libertate, Hunyadi hadai vagy 1848 mentését lehet megnyitni).", nv);
        return 0;
    }
    free(gA); gA = a; m = u; gVan = 1; gMod = 0; if (f != gNyitva) lstrcpynW(gNyitva, f, UT); eredeti_tarol(); kitolt(); latszik(); terkep_kezdo(); cim(); reg_ir(L"UtolsoMentes", f);
    if (sajat_szam(f)) { wchar_t b[80]; hini(sajat_szam(f), L"Nev", b, 80); allapot(1, L"Megnyitva: %ls. Az új játékok ezzel indulnak.", b); }
    else if (gK == J_1848 && fajl_fajta(f) == F_GYARI) allapot(1, L"Megnyitva: %ls. Ez a játék saját hadjárata; ha nem ezt akarod átírni, készíts belőle másikat az Új hadjárat gombbal.", nv);
    else allapot(1, fajl_fajta(f) == F_MENTES ? L"Megnyitva: %ls" : L"Megnyitva: %ls. Amit itt átírsz, az új játékokban lesz érvényes, a megkezdettekben nem.", nv);
    return 1;
}
static int cmpm(const void *a, const void *b) { return -CompareFileTime((const FILETIME *)((const char *)a + sizeof gM->ut), (const FILETIME *)((const char *)b + sizeof gM->ut)); }
/* a kampanyok neve a jatekok menujeben; a szam a kampanyNN.dat szama */
static const struct { int sz; const wchar_t *n; } KNEV[3][10] = {
    { { 20, L"Oktató hadjárat" }, { 21, L"Rákóczi népe, kurucok előre! (1703–1704)" }, { 22, L"A szerencse forgandó (1705–1707)" }, { 23, L"Mindent vagy semmit (1708–1711)" }, { 24, L"Magyarország: teljes hadjárat (1703–1711)" },
      { 31, L"Egy nemzet fegyverben (1775–1776)" }, { 32, L"A fordulat (1777–1779)" }, { 33, L"Út Yorktownba (1780–1781)" }, { 34, L"Amerika: teljes hadjárat (1775–1783)" } },
    { { 20, L"Oktató kampány" }, { 21, L"Mezid bég portyája (1442)" }, { 22, L"Sehábeddin hadjárata (1442–1443)" }, { 23, L"A hosszú hadjárat (1443–1444)" }, { 24, L"A várnai hadjárat (1444–1445)" },
      { 25, L"A rigómezei hadjárat (1448–1449)" }, { 26, L"Konstantinápoly felmentése (1453)" }, { 27, L"Nándorfehérvári hadjárat (1456)" }, { 28, L"Teljes hadjárat (1442–1456)" } },
    { { 10, L"Oktató hadjárat" }, { 16, L"Erdélyi hadjárat (1848–49)" }, { 11, L"Őszi hadjárat (1848)" }, { 12, L"Téli hadjárat (1848–49)" }, { 13, L"Tavaszi hadjárat (1849)" }, { 14, L"Nyári hadjárat (1849)" }, { 15, L"Teljes hadjárat (1848–49)" } } };
static void masolatmappa(const wchar_t *f, wchar_t *d);
static int van_masolat(const wchar_t *f)          /* szerkesztettuk-e mar ezt a fajlt */
{
    wchar_t d[UT], x[UT + 300]; const wchar_t *n = wcsrchr(f, L'\\') + 1; WIN32_FIND_DATAW w; HANDLE h;
    masolatmappa(f, d); _snwprintf(x, UT + 299, L"%ls\\%.*ls__*%ls", d, (int)wcslen(n) - 4, n, n + wcslen(n) - 4); x[UT + 299] = 0;
    if ((h = FindFirstFileW(x, &w)) == INVALID_HANDLE_VALUE) return 0;
    FindClose(h); return 1;
}
static void kampanylista(void)
{
    WIN32_FIND_DATAW d; HANDLE h; int i; wchar_t u[UT + 40], b[UT + 60]; HWND c = hw[K_MENTES];
    for (i = 0; i < 10 && KNEV[gK][i].sz; i++) {
        _snwprintf(u, UT - 1, L"%ls\\Data\\kampany%d.dat", gJ[gJa], KNEV[gK][i].sz); u[UT - 1] = 0; if (!letezik(u)) continue;
        wcscpy(gM[gMdb++].ut, u); _snwprintf(b, UT + 59, L"%ls%ls", KNEV[gK][i].n, van_masolat(u) ? L"  –  átírva" : L""); ComboBox_AddString(c, b);
    }
    if (gK == J_1848) for (i = 8; i < 100; i++) if (hvan(i)) { wchar_t n[80]; hut(0, i, gM[gMdb++].ut); hini(i, L"Nev", n, 80); _snwprintf(b, UT + 59, L"Saját: %ls", n); ComboBox_AddString(c, b); }
    if (gK != J_PL) return;
    _snwprintf(u, UT + 39, L"%ls\\campaigns\\*.cp?", gJ[gJa]); if ((h = FindFirstFileW(u, &d)) == INVALID_HANDLE_VALUE) return;
    do {
        size_t l = wcslen(d.cFileName); if (gMdb == MAXM || (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || l < 5) continue;
        if (_snwprintf(gM[gMdb].ut, UT - 1, L"%ls\\campaigns\\%ls", gJ[gJa], d.cFileName) < 0) continue;
        _snwprintf(b, UT + 59, L"Saját kampány: %.*ls%ls", (int)l - 4, d.cFileName, van_masolat(gM[gMdb].ut) ? L"  –  átírva" : L""); gMdb++; ComboBox_AddString(c, b);
    } while (FindNextFileW(h, &d));
    FindClose(h);
}
static void lista_be(const wchar_t *mappa)
{
    WIN32_FIND_DATAW d; wchar_t x[UT + 8]; HANDLE h; int i;
    _snwprintf(x, UT + 7, L"%ls\\*.sav", mappa); if ((h = FindFirstFileW(x, &d)) == INVALID_HANDLE_VALUE) return;
    do {
        size_t l = wcslen(d.cFileName); if (gMdb == MAXM || (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || l < 5 || lstrcmpiW(d.cFileName + l - 4, L".sav") || !_wcsnicmp(d.cFileName, L"cskorvege", 9)) continue;
        for (i = 0; i < gMdb; i++) if (!lstrcmpiW(wcsrchr(gM[i].ut, L'\\') + 1, d.cFileName)) break;
        if (i < gMdb) continue;
        _snwprintf(gM[gMdb].ut, UT - 1, L"%ls\\%ls", mappa, d.cFileName); gM[gMdb++].t = d.ftLastWriteTime;
    } while (FindNextFileW(h, &d));
    FindClose(h);
}
static void lista(const wchar_t *valaszt)
{
    int i, k = -1; wchar_t u[UT + 8], b[UT + 60]; HWND c = hw[K_MENTES]; SYSTEMTIME t; FILETIME ft;
    ComboBox_ResetContent(c); gMdb = 0; if (gJa < 0) return;
    if (gKamp) { kampanylista(); for (i = 0; i < gMdb; i++) if (valaszt && !lstrcmpiW(valaszt, gM[i].ut)) k = i; ComboBox_SetCurSel(c, k); return; }
    if (virtualis(gJ[gJa], u)) lista_be(u);
    _snwprintf(u, UT + 7, L"%ls\\Save", gJ[gJa]); lista_be(u);
    qsort(gM, gMdb, sizeof *gM, cmpm);
    for (i = 0; i < gMdb; i++) {
        const wchar_t *n = wcsrchr(gM[i].ut, L'\\') + 1; FileTimeToLocalFileTime(&gM[i].t, &ft); FileTimeToSystemTime(&ft, &t);
        _snwprintf(b, UT + 59, L"%.*ls     –  %04d.%02d.%02d. %02d:%02d", (int)wcslen(n) - 4, n, t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute); ComboBox_AddString(c, b);
        if (valaszt && !lstrcmpiW(valaszt, gM[i].ut)) k = i;
    }
    ComboBox_SetCurSel(c, k);
}
static void jatek_valt(int i, const wchar_t *mentes)
{
    if (i < 0) return;
    gJa = i; ComboBox_SetCurSel(hw[K_JATEK], i); nevek_be(gJ[i]); jatekok_ment(); bezar(); lista(mentes);
    i = ComboBox_GetCurSel(hw[K_MENTES]); if (i < 0 && gMdb) { i = 0; ComboBox_SetCurSel(hw[K_MENTES], 0); }
    if (i >= 0) nyit(gM[i].ut); else if (gKamp) allapot(0, L"Ennél a játéknál nem találok kampányfájlt."); else allapot(0, L"Ennél a játéknál még nincs mentés. Ments egyet a játékban, aztán kattints a Frissítés gombra.");
}
static void mod_valt(int kamp)       /* mentett jatekok <-> kampanyok */
{
    if (kamp != gKamp && szabad()) { gKamp = kamp; if (gJa >= 0) jatek_valt(gJa, NULL); }
    Button_SetCheck(hw[K_RMENT], gKamp ? BST_UNCHECKED : BST_CHECKED); Button_SetCheck(hw[K_RKAMP], gKamp ? BST_CHECKED : BST_UNCHECKED);
}
static void masolatmappa(const wchar_t *f, wchar_t *d) { lstrcpynW(d, f, UT); *wcsrchr(d, L'\\') = 0; wcsncat(d, L"\\" BIZT, UT - wcslen(d) - 1); }
static int ment(const wchar_t *hova)
{
    wchar_t d[UT], b[UT + 80], n[300]; SYSTEMTIME t; DWORD k; int *v; const wchar_t *nv = wcsrchr(hova, L'\\') + 1; int ok, sz = sajat_szam(hova); MENTES u;
    if (sz) m_lezar(&m);
    if (sz && !hadjarat_ep(m.a, m.n)) { uzenet(MB_ICONERROR, L"Ezt a hadjáratot a játék nem tudná betölteni, ezért nem mentettem.\n\nEgy tábornok csak egy sereget vezethet, és mindkét oldalnak kell legalább egy sereg."); return 0; }
    if (letezik(hova)) {                      /* az eddigi valtozat felretetele */
        masolatmappa(hova, d); CreateDirectoryW(d, NULL); GetLocalTime(&t); lstrcpynW(n, nv, 280); n[wcslen(n) - 4] = 0;
        _snwprintf(b, UT + 79, L"%ls\\%ls__%04d%02d%02d_%02d%02d%02d_%03d%ls", d, n, t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, nv + wcslen(nv) - 4);
        if (!CopyFileW(hova, b, TRUE)) { uzenet(MB_ICONERROR, L"Nem tudok biztonsági másolatot készíteni, ezért nem mentettem.\n\n%ls\n\nHa a játék a Program Files mappában van, indítsd a szerkesztőt rendszergazdaként.", d); return 0; }
    }
    m_lezar(&m);
    if (!kiir(hova, m.a, m.n * 4)) { uzenet(MB_ICONERROR, L"Nem sikerült menteni (hibakód: %lu).\n\n%ls\n\nHa a játék a Program Files mappában van, indítsd a szerkesztőt rendszergazdaként.", GetLastError(), hova); return 0; }
    v = beolvas(hova, &k); ok = v && k == (DWORD)m.n * 4 && !memcmp(v, m.a, k) && m_ertelmez(&u, v, m.n) == M_OK; free(v);
    if (!ok) { uzenet(MB_ICONERROR, L"A kiírt fájl visszaolvasva nem egyezik. Ne használd ezt a mentést."); return 0; }
    if (sz && !hvarosok(sz, m.a, m.n)) { uzenet(MB_ICONERROR, L"A városok fájlját nem sikerült kiírni (hibakód: %lu).", GetLastError()); return 0; }
    if (sz) { wchar_t w[UT]; hut(2, sz, w); WritePrivateProfileStringW(L"Hadjarat", L"Atirva", L"1", w); }      /* a telepito ezt mar nem irja felul */
    gMod = 0; lstrcpynW(gNyitva, hova, UT); reg_ir(L"UtolsoMentes", hova); lista(hova); cim();
    n[0] = 0; lstrcpynW(n, nv, 280); n[wcslen(n) - 4] = 0; 
    if (fajl_fajta(hova) == F_MENTES) allapot(1, L"Elmentve. A játékban: Kimentett játék, „%ls”.", n);
    else allapot(1, L"Elmentve. Az új játékok ezzel a kampánnyal már a módosított adatokkal indulnak.");
    return 1;
}
static void maskent(void)
{
    OPENFILENAMEW o = { sizeof o }; wchar_t f[UT], d[UT], sz[60] = L"Játékmentés (*.sav)\0*.sav\0", kit[8] = L".sav"; size_t l; int k;
    k = fajl_fajta(gNyitva); if (k == F_GYARI) return;
    if (k == F_SAJAT) { lstrcpynW(kit, gNyitva + wcslen(gNyitva) - 4, 8); memset(sz, 0, sizeof sz); l = swprintf(sz, 50, L"Kampány (*%ls)", kit); swprintf(sz + l + 1, 8, L"*%ls", kit); }
    lstrcpynW(d, gNyitva, UT); *wcsrchr(d, L'\\') = 0; lstrcpynW(f, wcsrchr(gNyitva, L'\\') + 1, UT);
    o.hwndOwner = gW; o.lpstrFilter = sz; o.lpstrFile = f; o.nMaxFile = UT - 8; o.lpstrInitialDir = d; o.lpstrDefExt = kit + 1;
    o.lpstrTitle = L"Mentés másként"; o.Flags = OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
    if (!GetSaveFileNameW(&o)) return;
    l = wcslen(f); if (l < 5 || lstrcmpiW(f + l - 4, kit)) wcscat(f, kit);
    ment(f);
}
static void vissza(void)             /* a legutobbi mentes elotti valtozat */
{
    wchar_t d[UT], x[UT + 300], leg[UT + 300] = L"", n[300]; WIN32_FIND_DATAW w; HANDLE h; size_t l;
    if (!gNyitva[0]) return;
    masolatmappa(gNyitva, d); lstrcpynW(n, wcsrchr(gNyitva, L'\\') + 1, 280); n[wcslen(n) - 4] = 0; l = wcslen(n);
    _snwprintf(x, UT + 299, L"%ls\\%ls__*%ls", d, n, gNyitva + wcslen(gNyitva) - 4);
    if ((h = FindFirstFileW(x, &w)) != INVALID_HANDLE_VALUE) {
        do if (wcslen(w.cFileName) == l + 2 + 19 + 4 && (!leg[0] || lstrcmpiW(w.cFileName, leg) > 0)) wcscpy(leg, w.cFileName); while (FindNextFileW(h, &w));
        FindClose(h);
    }
    if (!leg[0]) { uzenet(MB_ICONINFORMATION, fajl_fajta(gNyitva) == F_MENTES ? L"Ennek a mentésnek nincs korábbi változata: ezzel a programmal még nem mentetted felül." : L"Ez a kampány eredeti állapotban van: ezzel a programmal még nem írtad át."); return; }
    if (uzenet(MB_YESNO | MB_ICONQUESTION, L"Visszaállítsam „%ls” előző változatát, amely az utolsó szerkesztésed előtt volt?", n) != IDYES) return;
    swprintf(x, UT + 300, L"%ls\\%ls", d, leg);
    SetFileAttributesW(gNyitva, FILE_ATTRIBUTE_NORMAL);
    if (!MoveFileExW(x, gNyitva, MOVEFILE_REPLACE_EXISTING)) { uzenet(MB_ICONERROR, L"Nem sikerült visszaállítani (hibakód: %lu).", GetLastError()); return; }
    wcscpy(x, gNyitva); gMod = 0; if (nyit(x)) { if (sajat_szam(x)) hvarosok(sajat_szam(x), m.a, m.n); lista(x); allapot(1, L"Visszaállítva „%ls” előző változata.", n); }
}

/* ---------------------------------------------------------------- muveletek */
static int kijelolt(HWND l) { return ListView_GetSelectedCount(l); }
static LPARAM adat(HWND l, int r) { LVITEMW i = { 0 }; i.mask = LVIF_PARAM; i.iItem = r; ListView_GetItem(l, &i); return i.lParam; }
static int kell(void) { if (kijelolt(hw[K_SL])) return 1; allapot(0, L"Előbb jelölj ki egy sereget a listában. (Ctrl-lal többet is lehet, Ctrl+A: mind.)"); return 0; }
static int mezo(int id, int min, int max, int *v)          /* 0: ures, 1: jo, -1: hibas */
{
    wchar_t b[20], *v2; GetWindowTextW(hw[id], b, 20); if (!b[0]) return 0; *v = (int)wcstol(b, &v2, 10); return *v2 || *v < min || *v > max ? -1 : 1;
}
static void javit(int mor, int kesz, int tap, int ell, int tele)
{
    int r = -1, db = 0; if (!kell()) return;
    while ((r = ListView_GetNextItem(hw[K_SL], r, LVNI_SELECTED)) >= 0) { LPARAM p = adat(hw[K_SL], r); m_javit(&m, p >> 16, p & 0xffff, mor, kesz, tap, ell, tele); sereg_sor(r, p >> 16, p & 0xffff); db++; }
    modosult(); terkep_rajz(); allapot(1, L"%d sereg módosítva. A Mentés gombbal kerül be a játékba.", db);
}
static void mozgat(int x, int y, int varos)
{
    int r, h; LPARAM p; SEREG s; wchar_t b[300]; int o, i;
    if (!kell()) return;
    if (kijelolt(hw[K_SL]) != 1) { allapot(0, L"Áthelyezni egyszerre csak egy sereget lehet."); return; }
    r = ListView_GetNextItem(hw[K_SL], -1, LVNI_SELECTED); p = adat(hw[K_SL], r); o = (int)(p >> 16); i = p & 0xffff; m_sereg(&m, o, i, &s);
    if (varos >= 0 && m_kotott(&m, o, i, gTer[FX]) == H_OK && !m_melle(&m, o, i, gVar[FX][varos][0], gVar[FX][varos][1], gTer[FX], var(), &x, &y)) {
        if (PLM && m.fajta == 3 && varos == 69) uzenet(MB_ICONEXCLAMATION, L"Halifax körül itt csak tenger van.\n\nEhhez a játékpéldányhoz előbb telepítsd a Halifax-javítást: a Horton-HuszarGame-Fixes telepítőjében, a „Kiegészítők” oldalon jelöld be.\n\n%ls", gJ[gJa]);
        else allapot(0, L"%ls mellett nincs szabad szárazföldi mező.", varosnev(varos));
        return;
    }
    h = m_mozgat(&m, o, i, x, y, gTer[FX], var());
    if (h == H_OK) { sereg_sor(r, o, i); modosult(); terkep_rajz(); m_sereg(&m, o, i, &s); hely(&s, b); allapot(1, L"%ls új helye: %ls. A Mentés gombbal kerül be a játékba.", tabnev(o, s.tab), b); return; }
    allapot(0, h == H_ORSEG ? L"Ez várőrség, nem lehet elmozdítani." : h == H_HAJON ? L"Ez a sereg éppen hajón van, most nem lehet áthelyezni." : h == H_VIZ ? L"A %d;%d mező víz, oda nem lehet sereget tenni." : h == H_HEGY ? L"A %d;%d mező járhatatlan magas hegy, oda nem lehet sereget tenni." :
        h == H_ELLENSEG ? L"A %d;%d mezőn ellenséges sereg áll." : h == H_VAROS ? L"A %d;%d mezőn álló város nem ennek az oldalnak a birtokában van. Tedd mellé a sereget, és a játékban támadd meg." : L"Nincs %d;%d számú mező a térképen.", x, y);
}
static int CALLBACK rendez(LPARAM a, LPARAM b, LPARAM l)
{
    int irany = gRend[l] & 0x100 ? -1 : 1, o = gRend[l] & 0xff, r;
    if (l == 0) {
        SEREG s, t; int so = (int)(a >> 16), to = (int)(b >> 16), v[2]; wchar_t x[420], y[420]; m_sereg(&m, so, a & 0xffff, &s); m_sereg(&m, to, b & 0xffff, &t);
        if (o == 0) { wcscpy(x, tabnev(so, s.tab)); wcscpy(y, tabnev(to, t.tab)); r = lstrcmpiW(x, y); } else if (o == 2) { hely(&s, x); hely(&t, y); r = lstrcmpiW(x, y); }
        else { v[0] = o == 1 ? so : o == 3 ? s.letsz[1] : o == 4 ? s.letsz[0] : o == 5 ? s.letsz[2] : o == 6 ? s.mor : o == 7 ? s.kesz : o == 8 ? s.tap : s.ell; v[1] = o == 1 ? to : o == 3 ? t.letsz[1] : o == 4 ? t.letsz[0] : o == 5 ? t.letsz[2] : o == 6 ? t.mor : o == 7 ? t.kesz : o == 8 ? t.tap : t.ell; r = v[0] - v[1]; }
    } else {
        wchar_t x[200]; int *p = m.a + m.C + m.f->RV * a, *q = m.a + m.C + m.f->RV * b;
        if (o == 0) { lstrcpynW(x, varosnev((int)a), 200); r = lstrcmpiW(x, varosnev((int)b)); } else if (o == 1) r = gVar[FX][a][1] * 1000 + gVar[FX][a][0] - gVar[FX][b][1] * 1000 - gVar[FX][b][0]; else if (o == 2) r = p[0] - q[0]; else r = PLM ? p[16] - q[16] : 0;
    }
    return r ? r * irany : (a > b) - (a < b);
}

static void uj_sereg_ide(int x, int y);
#include "terkep.h"
static void oszlop(HWND l, int i, const wchar_t *t, int w, int j);
#include "ujsereg.h"
#include "hadj.h"

/* ---------------------------------------------------------------- ablak */
static HWND uj(int id, const wchar_t *o, const wchar_t *t, DWORD st, DWORD ex)
{
    HWND h = CreateWindowExW(ex, o, t, WS_CHILD | WS_VISIBLE | st, 0, 0, 10, 10, gW, (HMENU)(INT_PTR)id, gI, NULL);
    SendMessageW(h, WM_SETFONT, (WPARAM)gF, 0); hw[id] = h; return h;
}
#define GOMB(id, t) uj(id, L"BUTTON", t, WS_TABSTOP, 0)
#define FELIRAT(id, t) uj(id, L"STATIC", t, SS_CENTERIMAGE, 0)
#define SZAM(id, n) (uj(id, L"EDIT", L"", WS_TABSTOP | ES_NUMBER | ES_RIGHT | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE), Edit_LimitText(hw[id], n))
#define LEGORDULO(id, st) uj(id, L"COMBOBOX", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST | (st), 0)
static void oszlop(HWND l, int i, const wchar_t *t, int w, int j) { LVCOLUMNW c = { 0 }; c.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT; c.pszText = (wchar_t *)t; c.cx = S(w); c.fmt = j ? LVCFMT_RIGHT : LVCFMT_LEFT; ListView_InsertColumn(l, i, &c); }
static void letrehoz(void)
{
    int o, k; TCITEMW t = { 0 }; HWND l;
    FELIRAT(K_P + 80, L"Játék:"); LEGORDULO(K_JATEK, 0); GOMB(K_TALLOZ, L"Tallózás…");
    uj(K_RMENT, L"BUTTON", L"Mentett játékok", WS_TABSTOP | WS_GROUP | BS_RADIOBUTTON, 0); uj(K_RKAMP, L"BUTTON", L"Kampányok", BS_RADIOBUTTON, 0); Button_SetCheck(hw[K_RMENT], BST_CHECKED); LEGORDULO(K_MENTES, 0); GOMB(K_FRISS, L"Frissítés"); FELIRAT(K_INFO, L"");
    FELIRAT(K_P + 82, L"Pénz és készletek"); SendMessageW(hw[K_P + 82], WM_SETFONT, (WPARAM)gFv, 0);
    for (o = 0; o < 2; o++) uj(K_P + 50 + o, L"STATIC", L"", SS_RIGHT | SS_CENTERIMAGE, 0);
    for (k = 0; k < 7; k++) FELIRAT(K_P + 40 + k, PENZ[k].n);
    for (o = 0; o < 2; o++) for (k = 0; k < 7; k++) SZAM(K_P + o * 10 + k, 7);
    gFul = uj(K_FUL, WC_TABCONTROLW, L"", WS_TABSTOP | WS_CLIPSIBLINGS, 0); t.mask = TCIF_TEXT; t.pszText = L"Seregek"; TabCtrl_InsertItem(gFul, 0, &t); t.pszText = L"Térkép"; TabCtrl_InsertItem(gFul, 1, &t); t.pszText = L"Városok"; TabCtrl_InsertItem(gFul, 2, &t);
    l = uj(K_SL, WC_LISTVIEWW, L"", WS_TABSTOP | LVS_REPORT | LVS_SHOWSELALWAYS, WS_EX_CLIENTEDGE); ListView_SetExtendedListViewStyle(l, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);
    oszlop(l, 0, L"Sereg", 190, 0); oszlop(l, 1, L"Oldal", 100, 0); oszlop(l, 2, L"Hely", 190, 0); oszlop(l, 3, L"Gyalogos", 68, 1); oszlop(l, 4, L"Lovas", 56, 1); oszlop(l, 5, L"Ágyú", 48, 1); oszlop(l, 6, L"Morál", 50, 1); oszlop(l, 7, L"Készenlét", 70, 1); oszlop(l, 8, L"Tapasztalat", 78, 1); oszlop(l, 9, L"Ellátmány", 72, 1);
    l = uj(K_VL, WC_LISTVIEWW, L"", WS_TABSTOP | LVS_REPORT | LVS_SHOWSELALWAYS, WS_EX_CLIENTEDGE); ListView_SetExtendedListViewStyle(l, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);
    oszlop(l, 0, L"Város", 220, 0); oszlop(l, 1, L"Mező", 80, 0); oszlop(l, 2, L"Gazda", 140, 0); oszlop(l, 3, L"Készlet", 90, 1);
    FELIRAT(K_HCIM, L"Saját hadjáratok"); SendMessageW(hw[K_HCIM], WM_SETFONT, (WPARAM)gFv, 0); GOMB(K_HUJ, L"Új hadjárat…"); GOMB(K_HADAT, L"Név, dátumok, leírás…"); GOMB(K_HEXP, L"Exportálás fájlba…"); GOMB(K_HIMP, L"Importálás fájlból…"); GOMB(K_HTOR, L"Hadjárat törlése…");
    { HWND t = uj(K_TERKEP, L"HortonTerkep", L"", WS_TABSTOP, WS_EX_CLIENTEDGE); (void)t; } GOMB(K_ZKI, L"–"); GOMB(K_ZBE, L"+"); uj(K_ORSEGEK, L"BUTTON", L"várőrségek is", WS_TABSTOP | BS_AUTOCHECKBOX, 0);
    FELIRAT(K_P + 60, L"A kijelölt seregek feljavítása"); GOMB(K_MAX, L"Minden a legjobbra"); GOMB(K_UJSEREG, L"Új sereg…"); GOMB(K_SZERKSER, L"Szerkesztés…"); GOMB(K_UJEGYS, L"Egység hozzáadása…"); GOMB(K_TORSEREG, L"Törlés");
    FELIRAT(K_P + 61, L"Morál"); SZAM(K_MOR, 3); FELIRAT(K_P + 62, L"Készenlét"); SZAM(K_KESZ, 3); FELIRAT(K_P + 63, L"Tapasztalat"); SZAM(K_TAP, 3); FELIRAT(K_P + 64, L"Ellátmány"); SZAM(K_ELL, 3);
    uj(K_TELE, L"BUTTON", L"teljes létszám", WS_TABSTOP | BS_AUTOCHECKBOX, 0); GOMB(K_BEALL, L"Beállítás");
    FELIRAT(K_P + 65, L"A kijelölt sereg áthelyezése"); GOMB(K_HALIFAX, L"Halifax alá");
    FELIRAT(K_P + 66, L"Város mellé:"); LEGORDULO(K_VAROS, CBS_SORT); GOMB(K_MELLE, L"Áthelyezés");
    FELIRAT(K_P + 67, L"vagy mezőre:"); SZAM(K_X, 3); SZAM(K_Y, 3); SendMessageW(hw[K_X], EM_SETCUEBANNER, 1, (LPARAM)L"x"); SendMessageW(hw[K_Y], EM_SETCUEBANNER, 1, (LPARAM)L"y"); GOMB(K_IDE, L"Áthelyezés");
    FELIRAT(K_P + 72, L"A kijelölt városok új gazdája:"); LEGORDULO(K_GAZDA, 0); GOMB(K_ATAD, L"Beállítás"); FELIRAT(K_P + 73, L"Készlet:"); SZAM(K_KESZLET, 5); GOMB(K_KBEALL, L"Beállítás");
    FELIRAT(K_ALLAPOT, L""); GOMB(K_VISSZA, L"Előző változat visszaállítása"); GOMB(K_MASKENT, L"Mentés másként…"); GOMB(K_MENT, L"Mentés");
    SendMessageW(hw[K_MENT], WM_SETFONT, (WPARAM)gFv, 0);
    for (o = K_FUL + 1; o < 400; o++) if (hw[o]) SetWindowPos(hw[o], HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
}
static void H(int id, int x, int y, int w, int h) { if (hw[id]) MoveWindow(hw[id], S(x), S(y), S(w), S(h), TRUE); }
static void elrendez(int W, int Hh)
{
    int k, o, bx, tw, ty, y; W = MulDiv(W, 96, gDpi); Hh = MulDiv(Hh, 96, gDpi);
    H(K_P + 80, 12, 12, 60, 24); H(K_JATEK, 72, 12, W - 72 - 114, 400); H(K_TALLOZ, W - 104, 11, 92, 26);
    H(K_RMENT, 12, 44, 118, 24); H(K_RKAMP, 132, 44, 92, 24); H(K_MENTES, 228, 44, 380, 500); H(K_FRISS, 616, 43, 92, 26); H(K_INFO, 722, 44, W - 734, 24);
    H(K_P + 82, 12, 84, 260, 24); for (o = 0; o < 2; o++) H(K_P + 50 + o, 86 + o * 100, 108, 92, 24);
    for (k = 0, y = 136; k < 7; k++) { if (!penz_van(k)) continue; H(K_P + 40 + k, 12, y, 74, 24); for (o = 0; o < 2; o++) H(K_P + o * 10 + k, 86 + o * 100, y, 92, 24); y += 30; }
    H(K_HCIM, 12, 84, 266, 24); H(K_HUJ, 12, 114, 266, 32); H(K_HADAT, 12, 152, 266, 32); H(K_HEXP, 12, 208, 266, 32); H(K_HIMP, 12, 246, 266, 32); H(K_HTOR, 12, 302, 266, 32);
    bx = 296; tw = W - bx - 12; ty = 80; H(K_FUL, bx, ty, tw, Hh - ty - 56);
    y = Hh - 56 - (TabCtrl_GetCurSel(gFul) == 1 ? 68 : 142); H(K_SL, bx + 8, ty + 30, tw - 16, y - ty - 38); H(K_VL, bx + 8, ty + 30, tw - 16, Hh - 56 - 46 - ty - 38);
    H(K_TERKEP, bx + 8, ty + 30, tw - 16, y - ty - 38); H(K_ORSEGEK, W - 12 - 190, ty - 1, 108, 22); H(K_ZKI, W - 12 - 74, ty - 2, 34, 23); H(K_ZBE, W - 12 - 36, ty - 2, 34, 23);
    H(K_P + 60, bx + 10, y, 176, 24); H(K_MAX, bx + 188, y - 1, 124, 26); H(K_UJSEREG, bx + 326, y - 1, 78, 26); H(K_SZERKSER, bx + 408, y - 1, 94, 26); H(K_UJEGYS, bx + 506, y - 1, 136, 26); H(K_TORSEREG, bx + 646, y - 1, 64, 26);
    k = bx + 10; y += 32; H(K_P + 61, k, y, 40, 24); H(K_MOR, k + 40, y, 40, 24); H(K_P + 62, k + 92, y, 62, 24); H(K_KESZ, k + 154, y, 40, 24); H(K_P + 63, k + 206, y, 70, 24); H(K_TAP, k + 276, y, 40, 24); H(K_P + 64, k + 328, y, 62, 24); H(K_ELL, k + 390, y, 40, 24); H(K_TELE, k + 446, y, 106, 24); H(K_BEALL, k + 560, y - 1, 92, 26);
    y += 42; H(K_P + 65, k, y, 190, 24); H(K_HALIFAX, bx + 204, y - 1, 140, 26);
    y += 32; H(K_P + 66, k, y, 76, 24); H(K_VAROS, k + 76, y, 220, 500); H(K_MELLE, k + 302, y - 1, 92, 26); H(K_P + 67, k + 412, y, 78, 24); H(K_X, k + 490, y, 40, 24); H(K_Y, k + 534, y, 40, 24); H(K_IDE, k + 580, y - 1, 92, 26);
    y = Hh - 56 - 38; H(K_P + 72, k, y, 176, 24); H(K_GAZDA, k + 178, y, 140, 200); H(K_ATAD, k + 324, y - 1, 92, 26); H(K_P + 73, k + 440, y, 50, 24); H(K_KESZLET, k + 490, y, 60, 24); H(K_KBEALL, k + 556, y - 1, 92, 26);
    H(K_ALLAPOT, 12, Hh - 44, W - 12 - 470, 32); H(K_VISSZA, W - 452, Hh - 44, 190, 32); H(K_MASKENT, W - 256, Hh - 44, 126, 32); H(K_MENT, W - 124, Hh - 44, 112, 32);
}
static void talloz(void)
{
    BROWSEINFOW b = { 0 }; wchar_t u[UT] = L""; LPITEMIDLIST l; int i;
    b.hwndOwner = gW; b.lpszTitle = L"Válaszd ki a játék mappáját (amelyikben a Libertate.exe, Hunyadi.exe, 1848.exe vagy SzHarc.exe van):"; b.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE | BIF_NONEWFOLDERBUTTON | BIF_EDITBOX;
    if (!(l = SHBrowseForFolderW(&b))) return;
    SHGetPathFromIDListW(l, u); CoTaskMemFree(l); if (!szabad()) return;
    if (!lstrcmpiW(u + (wcslen(u) > 5 ? wcslen(u) - 5 : 0), L"\\Save")) u[wcslen(u) - 5] = 0;
    if ((i = jatek_fel(u)) < 0) uzenet(MB_ICONEXCLAMATION, L"Ebben a mappában nem találok Huszár Games játékot:\n\n%ls\n\nAzt a mappát válaszd, amelyikben a Libertate.exe, Hunyadi.exe, 1848.exe vagy SzHarc.exe van.", u); else jatek_valt(i, NULL);
}
static void parancs(int id, int kod)
{
    int i, v[4], r[4], x, y;
    if (id >= K_P && id < K_P + 20 && kod == EN_CHANGE && !gTolt && gVan) {
        int o = (id - K_P) / 10, k = (id - K_P) % 10; wchar_t b[20]; GetWindowTextW(hw[id], b, 20); if (!b[0]) return;
        x = _wtoi(b); if (x > PENZ[k].max) { x = PENZ[k].max; gTolt = 1; SetDlgItemInt(gW, id, x, 0); gTolt = 0; }
        if (!penz_van(k)) return;
        m.a[m.S[o] + PENZ[k].k] = x; if (PENZ[k].k == 6 && PLM) m.a[m.S[o] + 9] = x;       /* a Pro Libertatenal az ujonc ketszer szerepel */
        modosult(); return;
    }
    if (id >= K_P && id < K_P + 20 && kod == EN_KILLFOCUS && gVan && penz_van((id - K_P) % 10)) { gTolt = 1; SetDlgItemInt(gW, id, m.a[m.S[(id - K_P) / 10] + PENZ[(id - K_P) % 10].k], 0); gTolt = 0; return; }
    switch (id) {
    case K_JATEK: if (kod == CBN_SELCHANGE) { i = ComboBox_GetCurSel(hw[id]); if (i != gJa) { if (szabad()) jatek_valt(i, NULL); else ComboBox_SetCurSel(hw[id], gJa); } } break;
    case K_MENTES: if (kod == CBN_SELCHANGE) { i = ComboBox_GetCurSel(hw[id]); if (i >= 0) { wchar_t f[UT]; wcscpy(f, gM[i].ut); if (szabad()) { nyit(f); lista(f); } else lista(gNyitva); } } break;
    case K_RMENT: case K_RKAMP: if (kod == BN_CLICKED) mod_valt(id == K_RKAMP); break;
    case K_ZBE: nagyit_gomb(-1); break;
    case K_ZKI: nagyit_gomb(1); break;
    case K_ORSEGEK: terkep_rajz(); break;
    case K_UJSEREG: if (gVan) { if (TabCtrl_GetCurSel(gFul) != 1) { TabCtrl_SetCurSel(gFul, 1); latszik(); terkep_kezdo(); } gUjMod = !gUjMod; allapot(1, gUjMod ? L"Kattints a térképen arra a mezőre, ahova az új sereg kerüljön." : L"Nem vettél fel új sereget."); terkep_rajz(); } break;
    case K_UJEGYS: if (gVan) uj_egysegek(); break;
    case K_SZERKSER: if (gVan) sereg_szerk(); break;
    case K_TORSEREG: if (gVan) sereg_torol(); break;
    case K_TALLOZ: talloz(); break;
    case K_FRISS: { wchar_t f[UT]; wcscpy(f, gNyitva); if (gMod || f[0] == 0) lista(f[0] ? f : NULL); else { lista(f); if (letezik(f)) nyit(f); } if (!gVan) allapot(1, gKamp ? L"Válassz egy kampányt." : gMdb ? L"Válassz egy mentést." : L"Még nincs mentés."); else if (!gMod) allapot(1, L"A lista frissítve."); break; }
    case K_MAX: javit(100, 100, 100, 100, 1); break;
    case K_BEALL: { static const int e[4] = { K_MOR, K_KESZ, K_TAP, K_ELL }; int t = Button_GetCheck(hw[K_TELE]) == BST_CHECKED, van = t; for (i = 0; i < 4; i++) { r[i] = mezo(e[i], 1, 100, &v[i]); if (r[i] < 0) { allapot(0, L"Ide 1 és 100 közötti számot írj."); SetFocus(hw[e[i]]); return; } if (!r[i]) v[i] = -1; else van = 1; } if (!van) { allapot(0, L"Írj be legalább egy értéket, vagy jelöld be a teljes létszámot."); return; } javit(v[0], v[1], v[2], v[3], t); break; }
    case K_HALIFAX: mozgat(0, 0, 69); break;
    case K_MELLE: i = ComboBox_GetCurSel(hw[K_VAROS]); if (i >= 0) mozgat(0, 0, (int)ComboBox_GetItemData(hw[K_VAROS], i)); break;
    case K_IDE: if (mezo(K_X, 0, 999, &x) != 1 || mezo(K_Y, 0, 999, &y) != 1) allapot(0, L"Írd be a mező két számát. A játék bal oldali panelje mutatja, például 45;1."); else mozgat(x, y, -1); break;
    case K_ATAD: case K_KBEALL: {
        const wchar_t *miert = L"", *mi; wchar_t rn[60] = L""; int rossz = 0;
        if (!kijelolt(hw[K_VL])) { allapot(0, L"Előbb jelölj ki egy várost a listában."); break; }
        if (id == K_KBEALL && mezo(K_KESZLET, 0, 99999, &x) != 1) { allapot(0, L"Írd be, mennyi legyen a készlet."); break; }
        i = -1; while ((i = ListView_GetNextItem(hw[K_VL], i, LVNI_SELECTED)) >= 0) { int c = (int)adat(hw[K_VL], i); if (id == K_KBEALL) m.a[m.C + 26 * c + 16] = x; else if (!varos_atad(c, ComboBox_GetCurSel(hw[K_GAZDA]) + 1, &miert)) { rossz++; mi = varosnev(c); lstrcpynW(rn, mi, 60); } varos_sor(i, c); }
        if (!rossz || kijelolt(hw[K_VL]) > rossz) modosult();
        if (rossz) allapot(0, rossz > 1 ? L"%ls: %ls. (Összesen %d várost nem lehetett átadni.)" : L"%ls: %ls.", rn, miert, rossz); else allapot(1, L"Módosítva. A Mentés gombbal kerül be a játékba."); break; }
    case K_HUJ: hadj_uj(); break;
    case K_HADAT: hadj_adatok(); break;
    case K_HEXP: hadj_export(); break;
    case K_HIMP: hadj_import(); break;
    case K_HTOR: hadj_torol(); break;
    case K_MENT: if (gVan && gMod) ment(gNyitva); break;
    case K_MASKENT: if (gVan) maskent(); break;
    case K_VISSZA: vissza(); break;
    }
}
static LRESULT CALLBACK ablak(HWND w, UINT u, WPARAM p, LPARAM l)
{
    switch (u) {
    case WM_CREATE: gW = w; letrehoz(); latszik(); cim(); return 0;
    case WM_SIZE: if (p != SIZE_MINIMIZED) { elrendez(LOWORD(l), HIWORD(l)); InvalidateRect(w, NULL, TRUE); } return 0;
    case WM_GETMINMAXINFO: ((MINMAXINFO *)l)->ptMinTrackSize.x = S(1040); ((MINMAXINFO *)l)->ptMinTrackSize.y = S(560); return 0;
    case WM_COMMAND: parancs(LOWORD(p), HIWORD(p)); return 0;
    case WM_CTLCOLORSTATIC: if ((HWND)l == hw[K_ALLAPOT]) { SetTextColor((HDC)p, gSzin); SetBkMode((HDC)p, TRANSPARENT); return (LRESULT)GetSysColorBrush(COLOR_BTNFACE); }
        { int id = GetDlgCtrlID((HWND)l); if ((id >= K_P + 60 && id < K_P + 80) || id == K_TELE) { SetBkMode((HDC)p, TRANSPARENT); return (LRESULT)GetStockObject(WHITE_BRUSH); } } break;
    case WM_NOTIFY: { NMHDR *n = (NMHDR *)l;
        if (n->hwndFrom == gFul && n->code == TCN_SELCHANGE) { latszik(); terkep_kezdo(); }
        if ((n->hwndFrom == hw[K_SL] || n->hwndFrom == hw[K_VL]) && gVan) {
            int k = n->hwndFrom == hw[K_VL];
            if (n->code == LVN_COLUMNCLICK) { int o = ((NMLISTVIEW *)l)->iSubItem; gRend[k] = (gRend[k] & 0xff) == o && !(gRend[k] & 0x100) ? o | 0x100 : o; ListView_SortItems(n->hwndFrom, rendez, k); }
            if (n->code == LVN_ITEMCHANGED && !k) kijeloles_atvesz();
            if (n->code == NM_DBLCLK && !k) PostMessageW(w, WM_COMMAND, K_SZERKSER, 0);
            if (n->code == LVN_KEYDOWN && ((NMLVKEYDOWN *)l)->wVKey == 'A' && GetKeyState(VK_CONTROL) < 0) ListView_SetItemState(n->hwndFrom, -1, LVIS_SELECTED, LVIS_SELECTED);
        } return 0; }
    case WM_JATEK: { wchar_t *d = (wchar_t *)l; int r = gJdb, i = jatek_fel(d); free(d); if (i == r) jatekok_ment(); if (gJa < 0 && i >= 0) jatek_valt(i, NULL); return 0; }
    case WM_KESZ: if (gJa < 0) allapot(0, L"Nem találom a játékot. A Tallózás gombbal mutasd meg a mappáját."); return 0;
    case WM_CLOSE: if (szabad()) { WINDOWPLACEMENT q = { sizeof q }; wchar_t b[60]; if (GetWindowPlacement(w, &q)) { RECT r = q.rcNormalPosition; swprintf(b, 60, L"%ld %ld %ld %ld %d", r.left, r.top, r.right, r.bottom, q.showCmd == SW_SHOWMAXIMIZED); reg_ir(L"Ablak", b); } DestroyWindow(w); } return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(w, u, p, l);
}
int WINAPI wWinMain(HINSTANCE i, HINSTANCE e, LPWSTR c, int s)
{
    WNDCLASSEXW o = { sizeof o }; MSG g; NONCLIENTMETRICSW n = { sizeof n }; HDC d; INITCOMMONCONTROLSEX ic = { sizeof ic, ICC_LISTVIEW_CLASSES | ICC_TAB_CLASSES }; wchar_t b[UT], um[UT]; RECT r = { 0, 0, 0, 0 }; int max = 0, k, a = -1; (void)e; (void)c;
    gI = i; InitCommonControlsEx(&ic); CoInitialize(NULL); gM = calloc(MAXM, sizeof *gM);
    d = GetDC(NULL); gDpi = GetDeviceCaps(d, LOGPIXELSX); ReleaseDC(NULL, d);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof n, &n, 0); gF = CreateFontIndirectW(&n.lfMessageFont); n.lfMessageFont.lfWeight = FW_BOLD; gFv = CreateFontIndirectW(&n.lfMessageFont); gFt = gFv;
    o.lpfnWndProc = ablak; o.hInstance = i; o.hIcon = LoadIconW(i, L"IKON"); o.hIconSm = LoadImageW(i, L"IKON", IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), 0); o.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW); o.hbrBackground = GetSysColorBrush(COLOR_BTNFACE); o.lpszClassName = L"HortonMentes"; RegisterClassExW(&o);
    o.lpfnWndProc = terkep_ablak; o.hbrBackground = NULL; o.lpszClassName = L"HortonTerkep"; o.style = CS_DBLCLKS; RegisterClassExW(&o); o.style = 0;
    o.lpfnWndProc = uj_ablak; o.hbrBackground = GetSysColorBrush(COLOR_BTNFACE); o.lpszClassName = L"HortonUjSereg"; RegisterClassExW(&o);
    o.lpfnWndProc = szerk_ablak; o.lpszClassName = L"HortonSereg"; RegisterClassExW(&o);
    CreateWindowExW(WS_EX_CONTROLPARENT, L"HortonMentes", NEV, WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, 0, S(1290), GetSystemMetrics(SM_CYSCREEN) > S(860) ? S(800) : S(700), NULL, NULL, i, NULL);
    if (reg_olvas(HKEY_CURRENT_USER, REG_, L"Ablak", b) && swscanf(b, L"%ld %ld %ld %ld %d", &r.left, &r.top, &r.right, &r.bottom, &max) == 5 && MonitorFromRect(&r, MONITOR_DEFAULTTONULL)) SetWindowPos(gW, NULL, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOZORDER);
    ShowWindow(gW, max ? SW_SHOWMAXIMIZED : s); UpdateWindow(gW);
    /* ismert jatekok: sajat lista, majd a ket telepito bejegyzesei */
    for (k = 0; k < MAXJ; k++) { swprintf(um, 20, L"Jatek%d", k); if (reg_olvas(HKEY_CURRENT_USER, REG_, um, b)) jatek_fel(b); }
    if (reg_olvas(HKEY_LOCAL_MACHINE, L"Software\\Horton-Halifax-javitas", L"Mappa", b)) k = jatek_fel(b); 
    for (k = 0; k < 3; k++) { swprintf(um, 20, L"Mappa%d", k); if (reg_olvas(HKEY_LOCAL_MACHINE, L"Software\\Horton-HuszarGame-Fixes", um, b)) jatek_fel(b); }
    if (reg_olvas(HKEY_CURRENT_USER, REG_, L"UtolsoJatek", b)) a = jatek_fel(b);
    if (a < 0 && gJdb) a = 0;
    reg_olvas(HKEY_CURRENT_USER, REG_, L"UtolsoMentes", um);
    if (um[0] && fajl_fajta(um) != F_MENTES && letezik(um)) { gKamp = 1; Button_SetCheck(hw[K_RMENT], BST_UNCHECKED); Button_SetCheck(hw[K_RKAMP], BST_CHECKED); }
    if (a >= 0) jatek_valt(a, um);
    keres();
    while (GetMessageW(&g, NULL, 0, 0) > 0) {
        if (g.message == WM_KEYDOWN && g.wParam == 'S' && GetKeyState(VK_CONTROL) < 0) { SetFocus(gW); parancs(K_MENT, 0); continue; }
        if (!IsDialogMessageW(gW, &g)) { TranslateMessage(&g); DispatchMessageW(&g); }
    }
    return 0;
}
