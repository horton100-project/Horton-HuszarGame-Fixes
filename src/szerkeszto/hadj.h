/* Sajat hadjaratok az 1848-hoz: uj hadjarat, adatok, varosok gazdaja, exportalas, importalas, torles.
   A szerk.c resze (annak valtozoit hasznalja). Copyright (c) 2026 Szilvasi David, MIT License. UTF-8
   Egy hadjarat harom fajl a Data mappaban: kampany1N.dat (a hadallas), varos1N.dat (a varosok kezdeti gazdaja), hadjaratN.ini
   (nev, leirasok, datumok); N >= 8. A menube a v1848fx.dll teszi be. */
#define HMAX 99
#define HDB_MAX 32                                   /* ennyit mutat a jatek menuje */
#define HVE 700                                      /* a leiras hossza */
static const struct { int alap; const wchar_t *n, *kep; int v[3]; } HGY[7] = {      /* a gyari hadjaratok: menukep es zaro datum */
    { 10, L"Oktató", L"pictures\\tanulo.bmp", { 1849, 3, 1 } }, { 11, L"Ősz", L"pictures\\osz.bmp", { 1848, 12, 1 } }, { 12, L"Tél", L"pictures\\tel.bmp", { 1849, 3, 1 } },
    { 13, L"Tavasz", L"pictures\\tavasz.bmp", { 1849, 6, 1 } }, { 14, L"Nyár", L"pictures\\nyar.bmp", { 1849, 10, 1 } }, { 15, L"Teljes háború", L"pictures\\osszhad.bmp", { 1850, 1, 1 } }, { 16, L"Erdély", L"pictures\\erdely.bmp", { 1849, 6, 1 } } };
static const wchar_t *const HONAP[12] = { L"január", L"február", L"március", L"április", L"május", L"június", L"július", L"augusztus", L"szeptember", L"október", L"november", L"december" };

static void hut(int f, int n, wchar_t *u) { static const wchar_t *const s[] = { L"%ls\\Data\\kampany1%d.dat", L"%ls\\Data\\varos1%d.dat", L"%ls\\Data\\hadjarat%d.ini" }; _snwprintf(u, UT - 1, s[f], gJ[gJa], n); u[UT - 1] = 0; }
static int hvan(int n) { wchar_t u[UT]; int i; for (i = 0; i < 3; i++) { hut(i, n, u); if (!letezik(u)) return 0; } return 1; }
static int sajat_szam(const wchar_t *f)              /* a sajat hadjarat sorszama, vagy 0 */
{
    const wchar_t *n = wcsrchr(f, L'\\'); wchar_t *v; long s; n = n ? n + 1 : f;
    if (gK != J_1848 || _wcsnicmp(n, L"kampany1", 8)) return 0;
    s = wcstol(n + 8, &v, 10); return !lstrcmpiW(v, L".dat") && s >= 8 && s <= HMAX ? (int)s : 0;
}
static void hini(int n, const wchar_t *k, wchar_t *b, int max) { wchar_t u[UT]; hut(2, n, u); GetPrivateProfileStringW(L"Hadjarat", k, L"", b, max, u); }
static int hdatum(int n, const wchar_t *k, int *d) { wchar_t b[40]; hini(n, k, b, 40); return swscanf(b, L"%d.%d.%d", d, d + 1, d + 2) == 3 && d[1] >= 1 && d[1] <= 12 && d[2] >= 1 && d[2] <= 4; }
static int halap(int n) { wchar_t b[20]; int a; hini(n, L"Alap", b, 20); a = _wtoi(b); return a >= 10 && a <= 16 ? a : 11; }
static int hkep(int n) { wchar_t b[200]; int i; hini(n, L"Kep", b, 200); for (i = 0; i < 7; i++) if (!lstrcmpiW(b, HGY[i].kep)) return i; return halap(n) - 10; }
/* a hadjarat leirasa az ini-bol */
static void hbe(int n, HADJ *h)
{
    memset(h, 0, sizeof *h); hini(n, L"Nev", (wchar_t *)h->nev, 80); hini(n, L"Magyar", (wchar_t *)h->le[0], 900); hini(n, L"Osztrak", (wchar_t *)h->le[1], 900);
    h->alap = halap(n); h->kep = hkep(n); if (!hdatum(n, L"Kezdet", h->kezd)) { h->kezd[0] = 1848; h->kezd[1] = 9; h->kezd[2] = 1; } if (!hdatum(n, L"Vege", h->vege)) memcpy(h->vege, HGY[h->alap - 10].v, sizeof h->vege);
}
/* az idegen nyelvu nev es leiras ervenyet veszti, ha a magyart atirtak */
static int hki(int n, const HADJ *h)
{
    static const wchar_t *const K[3] = { L"Nev", L"Magyar", L"Osztrak" }; wchar_t u[UT], b[1000], r[1000], k[20]; int i, jo = 1; hut(2, n, u);
    if (!letezik(u)) { static const unsigned char ur[] = "\xff\xfe[\0H\0a\0d\0j\0a\0r\0a\0t\0]\0\r\0\n\0"; if (!kiir(u, ur, sizeof ur - 1)) return 0; }
    SetFileAttributesW(u, FILE_ATTRIBUTE_NORMAL);
    for (i = 0; i < 3; i++) {
        const wchar_t *s = (const wchar_t *)(i ? h->le[i - 1] : h->nev); hini(n, K[i], r, 1000); if (!wcscmp(r, s)) continue;
        jo &= WritePrivateProfileStringW(L"Hadjarat", K[i], s, u) != 0; _snwprintf(k, 20, L"%lsEn", K[i]); WritePrivateProfileStringW(L"Hadjarat", k, NULL, u);
    }
    swprintf(b, 40, L"%d.%d.%d", h->kezd[0], h->kezd[1], h->kezd[2]); jo &= WritePrivateProfileStringW(L"Hadjarat", L"Kezdet", b, u) != 0;
    swprintf(b, 40, L"%d.%d.%d", h->vege[0], h->vege[1], h->vege[2]); jo &= WritePrivateProfileStringW(L"Hadjarat", L"Vege", b, u) != 0;
    swprintf(b, 40, L"%d", h->alap); jo &= WritePrivateProfileStringW(L"Hadjarat", L"Alap", b, u) != 0;
    jo &= WritePrivateProfileStringW(L"Hadjarat", L"Kep", HGY[h->kep].kep, u) != 0; WritePrivateProfileStringW(L"Hadjarat", L"Atirva", L"1", u); WritePrivateProfileStringW(NULL, NULL, NULL, u); return jo;
}
/* az eredeti gyari hadjarat: a jatek fajlja, az azonos tartalmu parja, vagy a szerkeszto biztonsagi masolata */
static int *gyari_be(int alap, int *n)
{
    wchar_t u[UT], x[UT]; int i; DWORD l; int *a; WIN32_FIND_DATAW w; HANDLE h;
    for (i = 0; i < 2; i++) {
        if (i && alap != 11 && alap != 15) break;
        hut(0, (i ? 26 - alap : alap) - 10, u); a = beolvas(u, &l); if (a && ujjlenyomat(a, l) == GYARI[alap - 10]) { *n = l / 4; return a; } free(a);
    }
    _snwprintf(x, UT - 1, L"%ls\\Data\\" BIZT L"\\kampany%d__*.dat", gJ[gJa], alap); x[UT - 1] = 0;
    if ((h = FindFirstFileW(x, &w)) != INVALID_HANDLE_VALUE) {
        do { _snwprintf(u, UT - 1, L"%ls\\Data\\" BIZT L"\\%ls", gJ[gJa], w.cFileName); u[UT - 1] = 0; a = beolvas(u, &l); if (a && ujjlenyomat(a, l) == GYARI[alap - 10]) { FindClose(h); *n = l / 4; return a; } free(a); } while (FindNextFileW(h, &w));
        FindClose(h);
    }
    return NULL;
}
/* varos1N.dat a kiindulasi hadjarat varosfajljabol es az allas (a) varosaibol */
static int hvarosok(int szam, int *a, int n)
{
    wchar_t u[UT]; DWORD l; int al = halap(szam), i, na, *v, *g = gyari_be(al, &na), jo = 0; MENTES s, e; long long regi = 0, uj = 0;
    hut(1, al - 10, u); v = beolvas(u, &l);
    if (v && l == (75 * 19 + 1) * 4 && m_ertelmez(&s, a, n) == M_OK && s.V == 75) {
        if (g && m_ertelmez(&e, g, na) != M_OK) { free(g); g = NULL; }
        for (i = 0; i < 75 * 19; i++) regi += v[i];
        for (i = 0; i < 75; i++) { const int *t = s.a + s.C + s.f->RV * i, *q = g ? e.a + e.C + e.f->RV * i : NULL; if (q ? t[0] != q[0] || t[1] != q[1] : t[0] != v[19 * i + 5]) { v[19 * i + 5] = t[0]; v[19 * i + 13] = t[1]; } }
        for (i = 0; i < 75 * 19; i++) uj += v[i];
        v[75 * 19] = (int)(((v[75 * 19] + uj - regi) % 2000 + 2000) % 2000);        /* ellenorzo osszeg */
        hut(1, szam, u); jo = kiir(u, v, l);
    }
    free(v); free(g); return jo;
}
static int hszabad(void)
{ int n, db = 0, elso = 0; wchar_t u[UT]; for (n = 8; n <= HMAX; n++) { if (hvan(n)) db++; else if (n > 8 && !elso) { hut(0, n, u); if (!letezik(u)) elso = n; } } return db >= HDB_MAX ? 0 : elso; }      /* a 8-as a beepitett becsi hadjarate */
static void hrossz(void) { uzenet(MB_ICONERROR, L"Nem sikerült kiírni a hadjárat fájljait (hibakód: %lu).\n\n%ls\\Data\n\nHa a játék a Program Files mappában van, indítsd a szerkesztőt rendszergazdaként.", GetLastError(), gJ[gJa]); }
static void htorol_fajl(int n)             /* a biztonsagi masolatokkal egyutt: a sorszamot kesobb masik hadjarat kaphatja meg */
{
    wchar_t u[UT], x[UT]; int i; WIN32_FIND_DATAW w; HANDLE h;
    _snwprintf(x, UT - 1, L"%ls\\Data\\" BIZT L"\\kampany1%d__*.dat", gJ[gJa], n); x[UT - 1] = 0;
    if ((h = FindFirstFileW(x, &w)) != INVALID_HANDLE_VALUE) {
        do { _snwprintf(u, UT - 1, L"%ls\\Data\\" BIZT L"\\%ls", gJ[gJa], w.cFileName); u[UT - 1] = 0; SetFileAttributesW(u, FILE_ATTRIBUTE_NORMAL); DeleteFileW(u); } while (FindNextFileW(h, &w));
        FindClose(h);
    }
    for (i = 2; i >= 0; i--) { hut(i, n, u); SetFileAttributesW(u, FILE_ATTRIBUTE_NORMAL); DeleteFileW(u); } }
/* a: az allas; a sorszam es a datum bele kerul */
static int hletrehoz(int szam, const HADJ *h, int *a, int n)
{
    MENTES s; wchar_t u[UT]; int jo;
    if (m_ertelmez(&s, a, n) != M_OK) return 0;
    htorol_fajl(szam);                      /* esetleges maradekok */
    a[1] = szam; memcpy(a + s.datum, h->kezd, sizeof h->kezd); m_lezar(&s);
    jo = hki(szam, h) && hvarosok(szam, a, n); if (jo) { hut(0, szam, u); jo = kiir(u, a, n * 4); }
    if (!jo) { DWORD e = GetLastError(); htorol_fajl(szam); SetLastError(e); hrossz(); }
    return jo;
}
static void hmegnyit(int szam) { wchar_t u[UT]; hut(0, szam, u); if (nyit(u)) lista(u); }
static int hjavitas(void) { wchar_t u[UT]; _snwprintf(u, UT - 1, L"%ls\\v1848fx.dll", gJ[gJa]); u[UT - 1] = 0; return letezik(u); }
static void hkesz(int szam, const wchar_t *mi)
{
    hmegnyit(szam); if (!gVan) return;
    if (hjavitas()) allapot(1, L"%ls A játék következő indításakor ott lesz a Saját hadjáratok között.", mi);
    else { allapot(0, L"%ls A játékban csak a javítás telepítése után látszik.", mi); uzenet(MB_ICONEXCLAMATION, L"A hadjárat elkészült, de ebben a játékmappában nincs telepítve a Horton-javítás, ezért a játék menüjében nem fog megjelenni.\n\nFuttasd le a Horton-HuszarGame-Fixes telepítőjét erre a mappára."); }
}

/* ---- a hadjarat adatai: parbeszedablak */
enum { HA_ALAP = 10, HA_NEV, HA_KE, HA_KH, HA_KW, HA_VE, HA_VH, HA_VW, HA_KEP, HA_L0, HA_L1, HA_HIBA };
static HWND gHD, hh[24]; static int gHkesz, gHok, gHuj, gHalapdb; static HADJ gHA; static int gHi[64];     /* a kiindulasok sorszama a gM listaban */
static wchar_t (*gHut)[UT];
static void hhiba(const wchar_t *t) { SetWindowTextW(hh[HA_HIBA], t); }
static void hdatum_be(int e, const int *d) { ComboBox_SetCurSel(hh[e], d[0] - 1848); ComboBox_SetCurSel(hh[e + 1], d[1] - 1); ComboBox_SetCurSel(hh[e + 2], d[2] - 1); }
static void hdatum_ki(int e, int *d) { d[0] = 1848 + ComboBox_GetCurSel(hh[e]); d[1] = 1 + ComboBox_GetCurSel(hh[e + 1]); d[2] = 1 + ComboBox_GetCurSel(hh[e + 2]); }
static int hsorr(const int *d) { return (d[0] * 12 + d[1]) * 4 + d[2]; }
static void hkiindul(int i)                /* a kivalasztott kiindulas datumai es leirasa */
{
    const wchar_t *u = gHut[i]; int sz = sajat_szam(u), al; DWORD n; int *a; MENTES s; HADJ h;
    if (sz) hbe(sz, &h);
    else {
        memset(&h, 0, sizeof h); al = _wtoi(wcsrchr(u, L'\\') + 8); if (al < 10 || al > 16) al = 11;
        h.alap = al; h.kep = al - 10; memcpy(h.vege, HGY[al - 10].v, sizeof h.vege); h.kezd[0] = 1848; h.kezd[1] = 9; h.kezd[2] = 1;
        if ((a = beolvas(u, &n)) && m_ertelmez(&s, a, n / 4) == M_OK) memcpy(h.kezd, a + s.datum, sizeof h.kezd);
        free(a);
    }
    gHA.alap = h.alap; hdatum_be(HA_KE, h.kezd); hdatum_be(HA_VE, h.vege); ComboBox_SetCurSel(hh[HA_KEP], h.kep);
    SetWindowTextW(hh[HA_L0], (wchar_t *)h.le[0]); SetWindowTextW(hh[HA_L1], (wchar_t *)h.le[1]);
}
static void hszoveg(int id, unsigned short *k, int max)       /* egy sorba, a felesleges szokozok nelkul */
{
    wchar_t *b = calloc(4096, 2), *p; int n = 0; if (!b) return;
    GetWindowTextW(hh[id], b, 4096); for (p = b; *p && n < max - 1; p++) { wchar_t c = *p < 32 || *p == 160 ? L' ' : *p; if (c == L' ' && (!n || k[n - 1] == L' ')) continue; k[n++] = c; }
    while (n && k[n - 1] == L' ') n--;
    k[n] = 0; free(b);
}
static void hrendben(void)
{
    static HADJ h; h = gHA; hszoveg(HA_NEV, h.nev, 60); hszoveg(HA_L0, h.le[0], HVE + 1); hszoveg(HA_L1, h.le[1], HVE + 1); hdatum_ki(HA_KE, h.kezd); hdatum_ki(HA_VE, h.vege); h.kep = ComboBox_GetCurSel(hh[HA_KEP]);
    if (!h.nev[0]) { hhiba(L"Adj nevet a hadjáratnak."); SetFocus(hh[HA_NEV]); return; }
    if (hsorr(h.vege) <= hsorr(h.kezd)) { hhiba(L"A záró dátum legyen későbbi a kezdőnél."); SetFocus(hh[HA_VE]); return; }
    if (h.kezd[0] > 1849 || hsorr(h.kezd) < hsorr((const int[]){ 1848, 9, 1 })) { hhiba(L"A kezdet 1848 szeptembere és 1849 decembere között lehet."); SetFocus(hh[HA_KE]); return; }
    if (h.vege[0] == 1850 && (h.vege[1] > 1 || h.vege[2] > 1)) { hhiba(L"A hadjárat legkésőbb 1850 január 1. hetéig tarthat."); SetFocus(hh[HA_VE]); return; }
    gHA = h; gHok = 1; gHkesz = 1;
}
static LRESULT CALLBACK hadj_ablak(HWND w, UINT u, WPARAM p, LPARAM l)
{
    switch (u) {
    case WM_COMMAND: if (LOWORD(p) == IDOK) hrendben(); else if (LOWORD(p) == IDCANCEL) gHkesz = 1; else if (LOWORD(p) == HA_ALAP && HIWORD(p) == CBN_SELCHANGE) hkiindul(ComboBox_GetCurSel(hh[HA_ALAP])); return 0;
    case WM_CTLCOLORSTATIC: if ((HWND)l == hh[HA_HIBA]) { SetTextColor((HDC)p, RGB(179, 38, 30)); SetBkMode((HDC)p, TRANSPARENT); return (LRESULT)GetSysColorBrush(COLOR_BTNFACE); } break;
    case WM_CLOSE: gHkesz = 1; return 0;
    }
    return DefWindowProcW(w, u, p, l);
}
static HWND huj(int id, const wchar_t *o, const wchar_t *t, DWORD st, DWORD ex, int x, int y, int w, int h)
{ HWND c = CreateWindowExW(ex, o, t, WS_CHILD | WS_VISIBLE | st, S(x), S(y), S(w), S(h), gHD, (HMENU)(INT_PTR)id, gI, NULL); SendMessageW(c, WM_SETFONT, (WPARAM)gF, 0); if (id >= 10 && id < 24) hh[id] = c; return c; }
#define HF(t, x, y, w) huj(99, L"STATIC", t, SS_CENTERIMAGE, 0, x, y, w, 24)
#define HL(id, x, y, w) huj(id, L"COMBOBOX", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, 0, x, y, w, 400)
/* uj: a kiindulast is itt valasztjak ki; *kiindul: a gHut lista sorszama */
static int hadjarat_ablak(int uj, int *kiindul)
{
    static int reg; WNDCLASSW o = { 0 }; RECT r = { 0, 0, S(600), S(uj ? 474 : 436) }, g; MSG q; int y = 12, i, k; wchar_t b[20];
    if (!reg) { o.lpfnWndProc = hadj_ablak; o.hInstance = gI; o.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW); o.hbrBackground = GetSysColorBrush(COLOR_BTNFACE); o.lpszClassName = L"HortonHadjarat"; RegisterClassW(&o); reg = 1; }
    AdjustWindowRectEx(&r, WS_POPUP | WS_CAPTION | WS_SYSMENU, FALSE, WS_EX_DLGMODALFRAME); GetWindowRect(gW, &g); gHkesz = gHok = 0; gHuj = uj;
    gHD = CreateWindowExW(WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT, L"HortonHadjarat", uj ? L"Új hadjárat" : L"A hadjárat adatai", WS_POPUP | WS_CAPTION | WS_SYSMENU, (g.left + g.right - r.right + r.left) / 2, max(0, (g.top + g.bottom - r.bottom + r.top) / 2), r.right - r.left, r.bottom - r.top, gW, NULL, gI, NULL);
    if (!gHD) return 0;
    if (uj) { HF(L"Miből induljon:", 14, y, 100); HL(HA_ALAP, 118, y, 466); for (i = 0; i < gHalapdb; i++) { wchar_t n[200]; ComboBox_GetLBText(hw[K_MENTES], gHi[i], n); ComboBox_AddString(hh[HA_ALAP], n); } y += 38; }
    HF(L"A hadjárat neve:", 14, y, 100); huj(HA_NEV, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, 118, y, 466, 24); Edit_LimitText(hh[HA_NEV], 59); y += 38;
    for (k = 0; k < 2; k++) {
        int e = k ? HA_VE : HA_KE, x = 118; HF(k ? L"Vége:" : L"Kezdete:", 14, y, 100); HL(e, x, y, 70); HL(e + 1, x + 78, y, 110); HL(e + 2, x + 196, y, 70);
        for (i = 1848; i <= 1849 + k; i++) { swprintf(b, 20, L"%d", i); ComboBox_AddString(hh[e], b); }
        for (i = 0; i < 12; i++) ComboBox_AddString(hh[e + 1], HONAP[i]);
        for (i = 1; i < 5; i++) { swprintf(b, 20, L"%d. hét", i); ComboBox_AddString(hh[e + 2], b); }
        if (!k) { HF(L"Kép a menüben:", 406, y, 100); HL(HA_KEP, 406, y + 30, 178); for (i = 0; i < 7; i++) ComboBox_AddString(hh[HA_KEP], HGY[i].n); }
        y += 34;
    }
    y += 4;
    for (k = 0; k < 2; k++) { HF(k ? L"Leírás az osztrák oldalon játszónak:" : L"Leírás a magyar oldalon játszónak (ezt olvassa a hadjárat kiválasztásakor):", 14, y, 560); huj(HA_L0 + k, L"EDIT", L"", WS_TABSTOP | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL, WS_EX_CLIENTEDGE, 14, y + 24, 570, 96); Edit_LimitText(hh[HA_L0 + k], HVE); y += 128; }
    huj(HA_HIBA, L"STATIC", L"", 0, 0, 14, y + 8, 320, 34); huj(IDOK, L"BUTTON", uj ? L"Létrehozás" : L"Rendben", WS_TABSTOP | BS_DEFPUSHBUTTON, 0, 352, y + 8, 112, 30); huj(IDCANCEL, L"BUTTON", L"Mégse", WS_TABSTOP, 0, 472, y + 8, 112, 30);
    if (uj) { ComboBox_SetCurSel(hh[HA_ALAP], *kiindul); hkiindul(*kiindul); }
    else { SetWindowTextW(hh[HA_NEV], (wchar_t *)gHA.nev); SetWindowTextW(hh[HA_L0], (wchar_t *)gHA.le[0]); SetWindowTextW(hh[HA_L1], (wchar_t *)gHA.le[1]); hdatum_be(HA_KE, gHA.kezd); hdatum_be(HA_VE, gHA.vege); ComboBox_SetCurSel(hh[HA_KEP], gHA.kep); }
    EnableWindow(gW, FALSE); ShowWindow(gHD, SW_SHOW); SetFocus(hh[HA_NEV]);
    while (!gHkesz && GetMessageW(&q, NULL, 0, 0) > 0) if (!IsDialogMessageW(gHD, &q)) { TranslateMessage(&q); DispatchMessageW(&q); }
    if (uj) *kiindul = ComboBox_GetCurSel(hh[HA_ALAP]);
    EnableWindow(gW, TRUE); DestroyWindow(gHD); gHD = NULL; SetForegroundWindow(gW); return gHok;
}

/* ---- a gombok */
static void hadj_uj(void)
{
    int i, k = 0, sz; DWORD n; int *a; if (!szabad()) return;
    if (gMod) nyit(gNyitva);                                    /* nem kerte a modositasok menteset */
    if (!(sz = hszabad())) { uzenet(MB_ICONINFORMATION, L"Már %d saját hadjárat van, ennél többet a játék menüje nem mutat. Előbb törölj egyet.", HDB_MAX); return; }
    if (!(gHut = calloc(64, sizeof *gHut))) return;
    for (gHalapdb = i = 0; i < gMdb && gHalapdb < 64; i++) { if (!lstrcmpiW(gM[i].ut, gNyitva)) k = gHalapdb; gHi[gHalapdb] = i; wcscpy(gHut[gHalapdb++], gM[i].ut); }
    memset(&gHA, 0, sizeof gHA);
    if (gHalapdb && hadjarat_ablak(1, &k)) {
        if (!(a = beolvas(gHut[k], &n))) uzenet(MB_ICONERROR, L"Nem tudom beolvasni a kiindulási hadjáratot.");
        else { if (hletrehoz(sz, &gHA, a, n / 4)) hkesz(sz, L"A hadjárat elkészült, szerkesztheted."); free(a); }
    }
    free(gHut); gHut = NULL;
}
static int hkell(void) { int n = gVan ? sajat_szam(gNyitva) : 0; if (!n) allapot(0, L"Előbb válassz ki egy saját hadjáratot, vagy készíts egyet az Új hadjárat gombbal."); return n; }
static void hadj_adatok(void)
{
    int n = hkell(), k = 0; if (!n || !szabad()) return;
    if (gMod) nyit(gNyitva);
    hbe(n, &gHA); memcpy(gHA.kezd, m.a + m.datum, sizeof gHA.kezd); if (!hadjarat_ablak(0, &k)) return;
    if (!hki(n, &gHA)) { hrossz(); return; }
    if (memcmp(m.a + m.datum, gHA.kezd, sizeof gHA.kezd)) { memcpy(m.a + m.datum, gHA.kezd, sizeof gHA.kezd); if (!ment(gNyitva)) return; }
    hmegnyit(n); allapot(1, L"A hadjárat adatai elmentve.");
}
static void hadj_export(void)
{
    OPENFILENAMEW o = { sizeof o }; wchar_t f[UT], *p; int n = hkell(), na, *a; HADJ h; unsigned char *b; size_t l;
    if (!n || !szabad()) return;
    if (gMod) nyit(gNyitva);
    hbe(n, &h); memcpy(h.kezd, m.a + m.datum, sizeof h.kezd);
    if (!(a = gyari_be(h.alap, &na))) { uzenet(MB_ICONEXCLAMATION, L"Az exportáláshoz a játék eredeti kampany%d.dat fájlja kell, mert a hadjáratfájlba csak az ettől való eltérés kerül. Itt ez a fájl hiányzik vagy át van írva.\n\nTelepítsd újra a játékot, vagy állítsd vissza az eredeti hadjáratot.", h.alap); return; }
    lstrcpynW(f, (wchar_t *)h.nev, 80); for (p = f; *p; p++) if (wcschr(L"\\/:*?\"<>|", *p)) *p = L'-';
    wcscat(f, L".hadjarat");
    o.hwndOwner = gW; o.lpstrFilter = L"1848-hadjárat (*.hadjarat)\0*.hadjarat\0"; o.lpstrFile = f; o.nMaxFile = UT - 12; o.lpstrDefExt = L"hadjarat"; o.lpstrTitle = L"Hadjárat exportálása"; o.Flags = OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
    if (GetSaveFileNameW(&o)) {
        b = csomag_ir(&h, a, na, m.a, m.n, &l);
        if (!b || !kiir(f, b, (DWORD)l)) uzenet(MB_ICONERROR, L"Nem sikerült kiírni: %ls", f); else allapot(1, L"Exportálva: %ls. Ezt a fájlt küldheted el másnak.", wcsrchr(f, L'\\') ? wcsrchr(f, L'\\') + 1 : f);
        free(b);
    }
    free(a);
}
static void hadj_import(void)
{
    OPENFILENAMEW o = { sizeof o }; wchar_t f[UT] = L""; DWORD n; unsigned char *b; HADJ h; int na, *a = NULL, *k = NULL, nk = 0, e, sz;
    if (!szabad()) return;
    if (gMod) nyit(gNyitva);
    if (!(sz = hszabad())) { uzenet(MB_ICONINFORMATION, L"Már %d saját hadjárat van, ennél többet a játék menüje nem mutat. Előbb törölj egyet.", HDB_MAX); return; }
    o.hwndOwner = gW; o.lpstrFilter = L"1848-hadjárat (*.hadjarat)\0*.hadjarat\0Minden fájl\0*.*\0"; o.lpstrFile = f; o.nMaxFile = UT - 1; o.lpstrTitle = L"Hadjárat importálása"; o.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&o)) return;
    b = beolvas(f, &n);
    if (!b || csomag_fej(b, n, &h) != CS_OK) { uzenet(MB_ICONERROR, L"Ez nem hadjáratfájl, vagy megsérült:\n\n%ls", f); free(b); return; }
    if (uzenet(MB_YESNO | MB_ICONQUESTION, L"%ls\n\nKezdete: %d. %ls %d. hete\nVége: %d. %ls %d. hete\n\n%ls\n\nHozzáadjam a saját hadjárataidhoz?", (wchar_t *)h.nev, h.kezd[0], HONAP[h.kezd[1] - 1], h.kezd[2], h.vege[0], HONAP[h.vege[1] - 1], h.vege[2], (wchar_t *)h.le[0]) == IDYES) {
        a = gyari_be(h.alap, &na); e = a ? csomag_olvas(b, n, a, na, sz, &k, &nk) : CS_ALAP;
        if (e == CS_ALAP) uzenet(MB_ICONEXCLAMATION, L"Ehhez a hadjárathoz a játék eredeti kampany%d.dat fájlja kell, de itt hiányzik vagy át van írva.\n\nTelepítsd újra a játékot, vagy állítsd vissza az eredeti hadjáratot.", h.alap);
        else if (e != CS_OK) uzenet(MB_ICONERROR, L"A hadjáratfájl hibás, a játék nem tudná betölteni. Nem adtam hozzá.");
        else if (hletrehoz(sz, &h, k, nk)) hkesz(sz, L"Hozzáadva.");
    }
    free(a); free(b); free(k);
}
static void hadj_torol(void)
{
    wchar_t b[80]; int n = hkell(); if (!n) return;
    hini(n, L"Nev", b, 80);
    if (uzenet(MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2, L"Törlöd ezt a hadjáratot?\n\n%ls\n\nNem lehet visszavonni, és a vele elkezdett mentéseket sem lehet majd rendesen folytatni. Ha később még kellhet, előbb exportáld.", b) != IDYES) return;
    htorol_fajl(n); gMod = 0; jatek_valt(gJa, NULL); allapot(1, L"A hadjárat törölve: %ls", b);
}

/* ---- varosok atadasa (Pro Libertate: mind, 1848: csak sajat hadjaratban) */
static int varos_atad(int c, int uj, const wchar_t **miert)      /* uj: 1 vagy 2 */
{
    int *t = m.a + m.C + m.f->RV * c, x, y, k;
    if (PLM) { t[0] = uj; return 1; }
    if (t[0] == uj) return 1;
    x = gVar[FX][c][0]; y = gVar[FX][c][1];
    if (t[3] > 0) { *miert = L"várőrsége van. Olyan hadjáratból indulj ki, amelyben ez a vár már a másik oldalé"; return 0; }
    if (gVanVar[FX] && (m_foglalt(&m, x, y, -1) & (uj == 1 ? 2 : 1))) { *miert = L"az eddigi gazdájának serege áll benne. Előbb vidd el onnan"; return 0; }
    t[0] = t[1] = uj;
    if (gVanVar[FX]) { k = m.T + 2 * (x * m.H + y); if (m.a[k + 1] != uj) m.a[k] = m.a[k + 1] = 0; }       /* az ellenseg sanca megszunik */
    return 1;
}
static void varos_menu(int c)               /* jobb gomb a terkepen egy varoson */
{
    HMENU h = CreatePopupMenu(); wchar_t b[200]; const wchar_t *mi = L""; POINT p; int i, g = m_gazda(&m, c), k;
    _snwprintf(b, 199, L"%ls gazdája:", varosnev(c)); b[199] = 0; AppendMenuW(h, MF_STRING | MF_GRAYED, 9, b);
    for (i = 0; i < 2; i++) AppendMenuW(h, MF_STRING | (g == i + 1 ? MF_CHECKED : 0), i + 1, oldal(i));
    GetCursorPos(&p); k = TrackPopupMenu(h, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON, p.x, p.y, 0, gW, NULL); DestroyMenu(h);
    if (k < 1 || k > 2 || k == g) return;
    if (!varos_atad(c, k, &mi)) { allapot(0, L"%ls: %ls.", varosnev(c), mi); return; }
    for (i = 0; i < m.V; i++) if ((int)adat(hw[K_VL], i) == c) { varos_sor(i, c); break; }
    modosult(); terkep_rajz(); allapot(1, L"%ls új gazdája: %ls. A Mentés gombbal kerül be a játékba.", varosnev(c), oldal(k - 1));
}
