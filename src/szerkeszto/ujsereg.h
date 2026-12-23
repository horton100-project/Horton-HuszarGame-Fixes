/* Uj sereg felvetele, egysegek hozzaadasa, sereg torlese. A szerk.c resze (annak valtozoit hasznalja).
   Copyright (c) 2026 Szilvasi David, MIT License. UTF-8 */
static wchar_t *gFajNev[2][64], *gNemzet[2][24];      /* a jatek sajat egysegfajta- es nemzetnevei (palyaszoveg*.dat) */
static wchar_t **gEzNev[2];                           /* ezrednevek, a katalogussal egyezo sorrendben */
static EZRED *gKat[2]; static int gKatDb[2];          /* az ezrednevek katalogusa (unit2.dat, unit3.dat) */

static void fajtak_tisztit(void)
{ int f, i; for (f = 0; f < 2; f++) { for (i = 0; i < 64; i++) { free(gFajNev[f][i]); gFajNev[f][i] = NULL; } for (i = 0; i < 24; i++) { free(gNemzet[f][i]); gNemzet[f][i] = NULL; } if (gEzNev[f]) for (i = 0; i < 1600; i++) free(gEzNev[f][i]); free(gEzNev[f]); gEzNev[f] = NULL; free(gKat[f]); gKat[f] = NULL; gKatDb[f] = 0; } }
/* a fajl $-ral kezdodo sorai valasztjak el a szakaszokat: elso az egysegfajtak, masodik a nemzetek neve */
static void palyaszoveg_be(int f, const wchar_t *u)
{
    wchar_t *t[400] = { 0 }; int n = sorok(u, t, 400), i, sz = 0, k = 0, volt = 1;
    for (i = 0; i < n; i++) {
        if (t[i][0] == L'$') { if (!volt) { sz++; k = 0; } volt = 1; free(t[i]); continue; }
        {   /* a jatek betukeszletehez igazitott irasmod visszaalakitasa */
            static const struct { const wchar_t *mi; int h; wchar_t c; } J[] = { { L"elkelö", 5, L'ő' }, { L"emzetör", 5, L'ő' }, { L"atárör", 4, L'ő' }, { L"önnyü", 4, L'ű' } }; wchar_t *q; int j;
            for (j = 0; j < 4; j++) if ((q = wcsstr(t[i], J[j].mi)) != NULL) q[J[j].h] = J[j].c;
            while ((q = wcschr(t[i], L'$')) != NULL) *q = L'ű';
        }
        volt = 0; if (sz == 0 && k < 64) gFajNev[f][k++] = t[i]; else if (sz == 1 && k < 24) gNemzet[f][k++] = t[i]; else free(t[i]);
    }
}
static void katalogus_be(int f, const wchar_t *unit, const wchar_t *nevek)
{
    DWORD n; int *b = beolvas(unit, &n), rek = gK == J_PL ? 16 : 11, db, i, nd; wchar_t **t = calloc(1600, sizeof *t);
    if (b && t) {
        nd = sorok(nevek, t, 1600); db = (int)(n / 4) / rek; if (db > nd) db = nd;
        if ((gKat[f] = calloc(db + 1, sizeof(EZRED))) != NULL) for (gKatDb[f] = db, i = 0; i < db; i++) {
            const int *r = b + rek * i; EZRED *e = &gKat[f][i];
            if (gK == J_PL) { e->tipus = r[2]; e->oldal = r[1]; e->nemzet = r[10]; e->kesobb = r[7] > 0; } else { e->tipus = r[1]; e->oldal = r[0]; e->nemzet = r[6]; }
            if (!t[i][0] || wcsstr(t[i], L"rsége")) e->tipus = 0;              /* a varorsegek neve egy-egy varose */
        }
        gEzNev[f] = t; t = NULL;
    }
    free(t); free(b);
}
static void fajtak_be(const wchar_t *j)
{
    wchar_t u[UT + 40], v[UT + 40]; int f; fajtak_tisztit();
    if (gK == J_1848) { swprintf(u, UT + 40, L"%ls\\Data\\palyaszoveg11.dat", j); if (!letezik(u)) swprintf(u, UT + 40, L"%ls\\Data\\palyaszoveg21.dat", j); palyaszoveg_be(0, u); return; }
    for (f = 0; f < (gK == J_PL ? 2 : 1); f++) {
        swprintf(u, UT + 40, L"%ls\\Data\\palyaszoveg1%d.dat", j, f + 2); palyaszoveg_be(f, u);
        swprintf(u, UT + 40, L"%ls\\Data\\unit%d.dat", j, f + 2); swprintf(v, UT + 40, L"%ls\\Data\\unitname1%d.txt", j, f + 2); katalogus_be(f, u, v);
    }
}
static void fajta_nev(int o, int tipus, int nemzet, wchar_t *b)
{
    int k = m.jatek == J_1848 ? tipus - 1 : (tipus - 1) * 2 + o; const wchar_t *t = k >= 0 && k < 64 ? gFajNev[FX][k] : NULL, *n = nemzet >= 1 && nemzet <= 24 ? gNemzet[FX][nemzet - 1] : NULL;
    if (t) wcsncpy(b, t, 60); else swprintf(b, 60, L"%d. fajta", tipus);
    b[60] = 0; b[0] = (wchar_t)(INT_PTR)CharLowerW((LPWSTR)(UINT_PTR)b[0]);
    if (n && n[0] && n[0] != L'x') { wchar_t c[60]; lstrcpynW(c, n, 59); CharLowerW(c); wcscat(b, L" – "); wcscat(b, c); }
}

/* mintaegysegek: oldalankent, fajtankent es nemzetenkent egy-egy a jatek osszes hadjaratabol, hogy olyan
   egyseg is felveheto legyen, amelyik az eppen szerkesztett allasban meg nem szerepel */
static int *gMinta[2][2], gMintaDb[2][2]; static wchar_t gMintaJ[UT];
#define MINTA_MAX 80
static void mintak_be(void)
{
    int i, f, o, k, j, fx; wchar_t u[UT + 40]; DWORD n; if (gJa < 0) return;
    if (lstrcmpiW(gMintaJ, gJ[gJa])) {
        for (f = 0; f < 2; f++) for (o = 0; o < 2; o++) { free(gMinta[f][o]); gMinta[f][o] = NULL; gMintaDb[f][o] = 0; }
        wcscpy(gMintaJ, gJ[gJa]);
        for (i = 0; i < 10 && KNEV[gK][i].sz; i++) {
            int *a; MENTES t; swprintf(u, UT + 40, L"%ls\\Data\\kampany%d.dat", gJ[gJa], KNEV[gK][i].sz); a = beolvas(u, &n); if (!a) continue;
            if (n % 4 == 0 && m_ertelmez(&t, a, (int)(n / 4)) == M_OK && t.jatek == gK) for (fx = gK == J_PL ? t.fajta - 2 : 0, o = 0; o < 2; o++) for (k = 0; k < t.NU[o]; k++) {
                const int *v = a + t.U[o] + t.f->RU * k; int *g; if (!gMinta[fx][o] && !(gMinta[fx][o] = malloc(MINTA_MAX * 60 * sizeof(int)))) break;
                g = gMinta[fx][o]; for (j = 0; j < gMintaDb[fx][o] && (g[t.f->RU * j] != v[0] || g[t.f->RU * j + 7] != v[7]); j++) ;
                if (j == gMintaDb[fx][o] && j < MINTA_MAX && v[t.f->u_letsz] > 0) { memcpy(g + t.f->RU * j, v, t.f->RU * sizeof(int)); gMintaDb[fx][o]++; }
            }
            free(a);
        }
    }
    for (o = 0; o < 2; o++) { m.mint[o] = gMinta[FX][o]; m.mintdb[o] = gMintaDb[FX][o]; }
}

/* ---- parbeszedablak */
enum { D_OLDAL = 10, D_TISZT, D_FAJTA, D_DB, D_LETSZ, D_HOZZA, D_LISTA, D_KIVESZ, D_OSSZ, D_MOR, D_KESZ, D_TAP, D_ELL, D_HIBA, D_CIMKE = 40 };
static HWND gD, dh[70]; static int gDkesz, dO, dI, dX, dY; static UJEGYSEG dE[MAX_SEREGBEN]; static int dN;
static int dszam(int id, int min, int max, int *v) { wchar_t b[20], *q; GetWindowTextW(dh[id], b, 20); *v = (int)wcstol(b, &q, 10); return b[0] && !*q && *v >= min && *v <= max; }
static void dhiba(const wchar_t *f, ...) { wchar_t b[400]; va_list v; va_start(v, f); _vsnwprintf(b, 399, f, v); b[399] = 0; va_end(v); SetWindowTextW(dh[D_HIBA], b); }
static int dteljes(void) { int i = ComboBox_GetCurSel(dh[D_FAJTA]); return i < 0 ? 0 : m_teljes(&m, dO, LOWORD(ComboBox_GetItemData(dh[D_FAJTA], i))); }
static int van_seregben_db(int o, int i) { SEREG s; m_sereg(&m, o, i, &s); return s.db; }
static int van_seregben(void) { return dI < 0 ? 0 : van_seregben_db(dO, dI); }
static void dlista(void)
{
    int i, k, c[3] = { 0 }, db = 0; wchar_t b[300], n[140]; ListBox_ResetContent(dh[D_LISTA]);
    for (i = 0; i < dN; i++) {
        fajta_nev(dO, dE[i].tipus, dE[i].nemzet, n); for (k = 0; k < m.NU[dO] + m.mintdb[dO]; k++) { const int *u = k < m.NU[dO] ? m.a + m.U[dO] + m.f->RU * k : m.mint[dO] + m.f->RU * (k - m.NU[dO]); if (u[0] == dE[i].tipus) { if (u[1] >= 1 && u[1] <= 3) c[u[1] - 1] += dE[i].db * dE[i].letsz; break; } }
        swprintf(b, 300, L"%d ×  %ls,  egyenként %d", dE[i].db, n, dE[i].letsz); ListBox_AddString(dh[D_LISTA], b); db += dE[i].db;
    }
    swprintf(b, 300, L"Összesen: %d gyalogos, %d lovas, %d ágyú, %d egységben", c[1], c[0], c[2], db); SetWindowTextW(dh[D_OSSZ], b);
}
static void dfajtak(void)                 /* az oldalon a jatek barmelyik hadjarataban elofordulo egysegfajtak */
{
    int k, i; wchar_t b[140]; HWND c = dh[D_FAJTA]; ComboBox_ResetContent(c);
    for (k = 0; k < m.NU[dO] + m.mintdb[dO]; k++) {
        const int *u = k < m.NU[dO] ? m.a + m.U[dO] + m.f->RU * k : m.mint[dO] + m.f->RU * (k - m.NU[dO]); LPARAM p = MAKELPARAM(u[0], u[7]);
        if (gNemzet[FX][0] && (u[7] < 1 || u[7] > 24 || !gNemzet[FX][u[7] - 1])) continue;       /* helyi orsegek kulon jelolese */
        for (i = ComboBox_GetCount(c) - 1; i >= 0 && ComboBox_GetItemData(c, i) != p; i--) ;
        if (i < 0 && m_teljes(&m, dO, u[0])) { fajta_nev(dO, u[0], u[7], b); i = ComboBox_AddString(c, b); ComboBox_SetItemData(c, i, p); }
    }
    ComboBox_SetCurSel(c, 0); SetDlgItemInt(gD, D_DB, 1, 0); SetDlgItemInt(gD, D_LETSZ, dteljes(), 0);
}
static void dtisztek(int mostani)                /* a nevvel szereplo tabornokok kozul azok, akik eppen nem vezetnek sereget */
{
    int t, i, max = m.jatek == J_HUN ? (dO ? 200 : 300) : m.jatek == J_1848 ? (dO ? 60 : 42) : 100, *r; wchar_t b[460]; HWND c = dh[D_TISZT]; ComboBox_ResetContent(c);
    for (t = 1; t <= max; t++) {
        for (i = 0; i < m.NA[dO] && m.a[m.A[dO] + m.f->RA * i + m.f->a_tab] != t; i++) ;
        if ((i < m.NA[dO] && t != mostani) || !(r = m_tiszt(&m, dO, t)) || (t != mostani && !wcsncmp(tabnev(dO, t), L"Kinevezett tiszt", 16))) continue;
        _snwprintf(b, 459, L"%ls%ls", tabnev(dO, t), r[0] || t == mostani ? L"" : L"  (most nem elérhető: később érkezne, vagy már elesett)"); i = ComboBox_AddString(c, b); ComboBox_SetItemData(c, i, t);
    }
    for (i = 0, max = ComboBox_GetCount(c); i < max && !*m_tiszt(&m, dO, (int)ComboBox_GetItemData(c, i)); i++) ;      /* az elso elerheto */
    if (mostani) { for (i = 0; i < max && ComboBox_GetItemData(c, i) != mostani; i++) ; if (i == max) { i = ComboBox_AddString(c, tabnev(dO, mostani)); ComboBox_SetItemData(c, i, mostani); max++; } }
    ComboBox_SetCurSel(c, i < max ? i : 0);
}
static void doldal(int o) { dO = o; dN = 0; dtisztek(0); dfajtak(); dlista(); dhiba(L""); }
static int gUjOk;
static int cserel(int *b, int n);
static int dkesz(void)
{
    int v[4], i, h, n, *b, tab = 0, db = 0; static const int id[4] = { D_MOR, D_KESZ, D_TAP, D_ELL };
    if (!dN) { dhiba(L"Előbb adj hozzá legalább egy egységet a Hozzáad gombbal."); return 0; }
    for (i = 0; i < 4; i++) if (!dszam(id[i], 1, 100, &v[i])) { dhiba(L"A morál, készenlét, tapasztalat és ellátmány 1 és 100 közötti szám."); SetFocus(dh[id[i]]); return 0; }
    for (i = 0; i < dN; i++) db += dE[i].db;
    if (dI < 0) {
        i = ComboBox_GetCurSel(dh[D_TISZT]); if (i < 0) { dhiba(L"Ennek az oldalnak nincs szabad tábornoka."); return 0; }
        tab = (int)ComboBox_GetItemData(dh[D_TISZT], i);
        if ((h = m_mehet(&m, dO, -1, dX, dY, gTer[FX], var())) != H_OK) { dhiba(L"%ls: %ls.", oldal(dO), mozgat_uzenet(h)); return 0; }
    }
    b = m_bovit(&m, dO, dI, tab, dX, dY, dE, dN, v, gKat[FX], gKatDb[FX], &n, &h);
    if (!b) { dhiba(h == U_SOKSEREG ? L"Ennek az oldalnak már %d serege van, többet a játék nem bír el." : h == U_SOKEGYSEG ? L"Ennek az oldalnak így túl sok egysége lenne: a játék legfeljebb %d-at bír el." : h == U_NINCSMINTA ? L"Ennek az oldalnak nincs olyan serege, amelyről mintát vehetnék." : L"Nem sikerült felvenni a sereget.", h == U_SOKSEREG ? m.NA[dO] : MAX_EGYSEG); return 0; }
    i = dI < 0 ? m.NA[dO] : dI; if (!cserel(b, n)) return 0;
    if (dI < 0) { short (*e)[2] = realloc(gEredeti[dO], (m.NA[dO] + 1) * sizeof *e); if (e) { gEredeti[dO] = e; e[i][0] = (short)dX; e[i][1] = (short)dY; } }
    gKo = dO; gKi = i; return 1;
}
static LRESULT CALLBACK uj_ablak(HWND w, UINT u, WPARAM p, LPARAM l)
{
    switch (u) {
    case WM_CLOSE: gDkesz = 1; return 0;
    case WM_CTLCOLORSTATIC: if ((HWND)l == dh[D_HIBA]) { SetTextColor((HDC)p, RGB(179, 38, 30)); SetBkMode((HDC)p, TRANSPARENT); return (LRESULT)GetSysColorBrush(COLOR_BTNFACE); } break;
    case WM_COMMAND: {
        int id = LOWORD(p), kod = HIWORD(p), db, le, i, t, van;
        if (id == IDCANCEL) gDkesz = 1;
        if (id == IDOK && dkesz()) { gUjOk = 1; gDkesz = 1; }
        if (id == D_OLDAL && kod == CBN_SELCHANGE) doldal(ComboBox_GetCurSel(dh[D_OLDAL]));
        if (id == D_FAJTA && kod == CBN_SELCHANGE) SetDlgItemInt(gD, D_LETSZ, dteljes(), 0);
        if (id == D_HOZZA && (i = ComboBox_GetCurSel(dh[D_FAJTA])) >= 0) {
            LPARAM q = ComboBox_GetItemData(dh[D_FAJTA], i); t = dteljes(); for (van = van_seregben(), i = 0; i < dN; i++) van += dE[i].db;
            if (!dszam(D_DB, 1, MAX_SEREGBEN, &db) || van + db > MAX_SEREGBEN) dhiba(L"Egy seregben legfeljebb %d egység lehet, most %d van benne.", MAX_SEREGBEN, van);
            else if (!dszam(D_LETSZ, 1, t, &le)) dhiba(L"Ennél a fajtánál egy egység létszáma 1 és %d közötti lehet. Nagyobb sereghez több egységet adj hozzá.", t);
            else { dE[dN].tipus = LOWORD(q); dE[dN].nemzet = HIWORD(q); dE[dN].db = db; dE[dN++].letsz = le; dlista(); dhiba(L""); }
        }
        if (id == D_KIVESZ) { i = ListBox_GetCurSel(dh[D_LISTA]); if (i < 0) i = dN - 1; if (i >= 0) { memmove(dE + i, dE + i + 1, (dN - i - 1) * sizeof *dE); dN--; dlista(); } }
        return 0; }
    }
    return DefWindowProcW(w, u, p, l);
}
static HWND duj(int id, const wchar_t *o, const wchar_t *t, DWORD st, DWORD ex, int x, int y, int w, int h)
{ HWND c = CreateWindowExW(ex, o, t, WS_CHILD | WS_VISIBLE | st, S(x), S(y), S(w), S(h), gD, (HMENU)(INT_PTR)id, gI, NULL); SendMessageW(c, WM_SETFONT, (WPARAM)gF, 0); if (id < 70) dh[id] = c; return c; }
/* i < 0: uj sereg az x;y mezon; kulonben egysegek az o oldal i. seregehez */
static int parbeszed(int o, int i, int x, int y)
{
    RECT r = { 0, 0, S(560), S(470) }, g; MSG q; wchar_t b[600], hl[420]; int k, dy = i < 0 ? 0 : -64; SEREG s; HWND c;
    static const wchar_t *const en[4] = { L"Morál", L"Készenlét", L"Tapasztalat", L"Ellátmány" }; static const int ert[4] = { 70, 100, 60, 100 };
    mintak_be(); dI = i; dX = x; dY = y; dO = o; dN = 0; gUjOk = gDkesz = 0; r.bottom += S(dy);
    if (i < 0) { memset(&s, 0, sizeof s); s.x = x; s.y = y; hely(&s, hl); _snwprintf(b, 599, L"Új sereg: %ls", hl); } else { m_sereg(&m, o, i, &s); _snwprintf(b, 599, L"Egységek hozzáadása: %ls", tabnev(o, s.tab)); }
    AdjustWindowRectEx(&r, WS_POPUP | WS_CAPTION | WS_SYSMENU, FALSE, WS_EX_DLGMODALFRAME); GetWindowRect(gW, &g);
    gD = CreateWindowExW(WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT, L"HortonUjSereg", b, WS_POPUP | WS_CAPTION | WS_SYSMENU, (g.left + g.right - r.right + r.left) / 2, (g.top + g.bottom - r.bottom + r.top) / 2, r.right - r.left, r.bottom - r.top, gW, NULL, gI, NULL);
    memset(dh, 0, sizeof dh);
    if (i < 0) {
        duj(D_CIMKE, L"STATIC", L"Oldal:", SS_CENTERIMAGE, 0, 14, 12, 80, 24); c = duj(D_OLDAL, L"COMBOBOX", L"", WS_TABSTOP | CBS_DROPDOWNLIST, 0, 98, 12, 180, 200); ComboBox_AddString(c, oldal(0)); ComboBox_AddString(c, oldal(1)); ComboBox_SetCurSel(c, o);
        duj(D_CIMKE + 1, L"STATIC", L"Tábornok:", SS_CENTERIMAGE, 0, 14, 44, 80, 24); duj(D_TISZT, L"COMBOBOX", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_SORT, 0, 98, 44, 446, 400);
    }
    duj(D_CIMKE + 2, L"STATIC", L"Egység:", SS_CENTERIMAGE, 0, 14, 84 + dy, 80, 24); duj(D_FAJTA, L"COMBOBOX", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_SORT, 0, 98, 84 + dy, 446, 400);
    duj(D_CIMKE + 3, L"STATIC", L"Darab:", SS_CENTERIMAGE, 0, 14, 116 + dy, 80, 24); duj(D_DB, L"EDIT", L"1", WS_TABSTOP | ES_NUMBER | ES_RIGHT, WS_EX_CLIENTEDGE, 98, 116 + dy, 50, 24);
    duj(D_CIMKE + 4, L"STATIC", L"létszám egyenként:", SS_CENTERIMAGE | SS_RIGHT, 0, 154, 116 + dy, 130, 24); duj(D_LETSZ, L"EDIT", L"", WS_TABSTOP | ES_NUMBER | ES_RIGHT, WS_EX_CLIENTEDGE, 290, 116 + dy, 70, 24);
    duj(D_HOZZA, L"BUTTON", L"Hozzáad", WS_TABSTOP, 0, 372, 115 + dy, 82, 26); duj(D_KIVESZ, L"BUTTON", L"Kivesz", WS_TABSTOP, 0, 462, 115 + dy, 82, 26);
    duj(D_LISTA, L"LISTBOX", L"", WS_TABSTOP | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT, WS_EX_CLIENTEDGE, 14, 150 + dy, 530, 150); c = duj(D_OSSZ, L"STATIC", L"", SS_CENTERIMAGE, 0, 14, 306 + dy, 530, 24); SendMessageW(c, WM_SETFONT, (WPARAM)gFv, 0);
    for (k = 0; k < 4; k++) { duj(D_CIMKE + 5 + k, L"STATIC", en[k], SS_CENTERIMAGE, 0, 14 + k * 134, 340 + dy, 72, 24); swprintf(hl, 20, L"%d", ert[k]); duj(D_MOR + k, L"EDIT", hl, WS_TABSTOP | ES_NUMBER | ES_RIGHT, WS_EX_CLIENTEDGE, 88 + k * 134, 340 + dy, 42, 24); }
    duj(D_HIBA, L"STATIC", L"", 0, 0, 14, 374 + dy, 530, 40);
    c = duj(IDOK, L"BUTTON", i < 0 ? L"Sereg felvétele" : L"Egységek hozzáadása", WS_TABSTOP | BS_DEFPUSHBUTTON, 0, 266, 424 + dy, 170, 32); SendMessageW(c, WM_SETFONT, (WPARAM)gFv, 0); duj(IDCANCEL, L"BUTTON", L"Mégse", WS_TABSTOP, 0, 444, 424 + dy, 100, 32);
    if (i < 0) doldal(o); else { dfajtak(); dlista(); }
    EnableWindow(gW, FALSE); ShowWindow(gD, SW_SHOW); SetFocus(i < 0 ? dh[D_TISZT] : dh[D_FAJTA]);
    while (!gDkesz && GetMessageW(&q, NULL, 0, 0) > 0) if (!IsDialogMessageW(gD, &q)) { TranslateMessage(&q); DispatchMessageW(&q); }
    EnableWindow(gW, TRUE); DestroyWindow(gD); gD = NULL; SetForegroundWindow(gW); return gUjOk;
}

/* ---- sereg szerkesztese: tabornok es egysegek */
static HWND gS, sl, sh[24]; static int gSkesz, gSok, sO, sI, sTab, *sR; static char *sKi;
enum { B_LISTA = 10, B_TISZT, B_LETSZ, B_MOR, B_KESZ, B_TAP, B_ELL, B_ATIR, B_KIVESZ, B_HIBA, B_OSSZ };
static const wchar_t *egysegnev(int o, const int *u)
{
    static wchar_t b[300]; int id = m.jatek == J_1848 ? 0 : u[29]; wchar_t n[140]; fajta_nev(o, u[0], u[7], n);
    if (id >= 1 && gEzNev[FX] && id <= gKatDb[FX] && gEzNev[FX][id - 1] && gEzNev[FX][id - 1][0]) _snwprintf(b, 299, L"%ls  (%ls)", gEzNev[FX][id - 1], n); else _snwprintf(b, 299, L"%d. %ls", u[2], n);
    b[299] = 0; return b;
}
static int smezo(int k) { const FORMA *f = m.f; return k == 0 ? f->u_letsz : k == 1 ? f->u_mor : k == 2 ? f->u_kesz : k == 3 ? f->u_tap : f->u_ell; }
static void ssor(int r, int k) { int j; const int *u = sR + m.f->RU * k; ListView_SetItemText(sl, r, 0, (wchar_t *)egysegnev(sO, u)); for (j = 0; j < 5; j++) lszam(sl, r, j + 1, u[smezo(j)]); }
static void sossz(void)
{
    int k, c[4] = { 0 }, db = 0; wchar_t b[200];
    for (k = 0; k < m.NU[sO]; k++) { const int *u = sR + m.f->RU * k; if (u[m.f->u_sereg] != sI + 1 || sKi[k]) continue; db++; if (u[1] >= 1 && u[1] <= 3) c[u[1]] += u[m.f->u_letsz]; }
    swprintf(b, 200, L"Összesen: %d gyalogos, %d lovas, %d ágyú, %d egységben", c[2], c[1], c[3], db); SetWindowTextW(sh[B_OSSZ], b);
}
static void slista(void)
{
    int k, r = 0; LVITEMW it = { 0 }; it.mask = LVIF_PARAM; ListView_DeleteAllItems(sl);
    for (k = 0; k < m.NU[sO]; k++) if (sR[m.f->RU * k + m.f->u_sereg] == sI + 1 && !sKi[k]) { it.iItem = r; it.lParam = k; ListView_InsertItem(sl, &it); ssor(r++, k); }
    sossz();
}
static void shiba(const wchar_t *t) { SetWindowTextW(sh[B_HIBA], t); }
static void satir(void)
{
    int r = -1, j, v[5], van = 0, kell0[5], tul = 0; wchar_t b[20], *q, x[200];
    if (!ListView_GetSelectedCount(sl)) { shiba(L"Előbb jelölj ki egy egységet a listában. (Ctrl-lal többet is lehet, Ctrl+A: mind.)"); return; }
    for (j = 0; j < 5; j++) {
        GetWindowTextW(sh[B_LETSZ + j], b, 20); if (!(kell0[j] = b[0] != 0)) continue;
        van = 1; v[j] = (int)wcstol(b, &q, 10); if (*q || v[j] < 1 || (j && v[j] > 100)) { shiba(j ? L"A morál, készenlét, tapasztalat és ellátmány 1 és 100 közötti szám." : L"A létszám legalább 1 legyen. Ha nem kell az egység, vedd ki."); SetFocus(sh[B_LETSZ + j]); return; }
    }
    if (!van) { shiba(L"Írj be legalább egy új értéket. Ami üresen marad, az nem változik."); return; }
    while ((r = ListView_GetNextItem(sl, r, LVNI_SELECTED)) >= 0) {
        int k = (int)adat(sl, r), *u = sR + m.f->RU * k, t = m_teljes(&m, sO, u[0]);
        for (j = 0; j < 5; j++) if (kell0[j]) {
            int e = v[j]; if (!j && t && e > t) { e = t; tul = t; }
            if (!j && u[m.f->u_letsz] == e) continue;                       /* ami nem valtozik, ahhoz nem nyulunk */
            u[smezo(j)] = e;
            if (!j && m.f->u_szaz >= 0 && t) { int p = (e * 100 + t / 2) / t; u[m.f->u_szaz] = p < 1 ? 1 : p; }
            if (j == 1 && m.jatek == J_PL && m.f->u_mormax >= 0 && u[m.f->u_mormax] < e) u[m.f->u_mormax] = e;
        }
        ssor(r, k);
    }
    for (j = 0; j < 5; j++) SetWindowTextW(sh[B_LETSZ + j], L"");      /* hogy a kovetkezo kijeloltre veletlenul se keruljon ra */
    sossz(); if (tul) { swprintf(x, 200, L"Egy egység csak a teljes létszámig tölthető fel (például %d), ahol többet írtál, ott azt állítottam be.", tul); shiba(x); } else shiba(L"");
}
static void skivesz(void)
{
    int r = -1, n = ListView_GetSelectedCount(sl);
    if (!n) { shiba(L"Előbb jelölj ki egy egységet a listában."); return; }
    if (n >= ListView_GetItemCount(sl)) { shiba(L"Legalább egy egységnek maradnia kell. Az egész sereget a Törlés gombbal lehet eltávolítani."); return; }
    while ((r = ListView_GetNextItem(sl, r, LVNI_SELECTED)) >= 0) sKi[adat(sl, r)] = 1;
    slista(); shiba(L"");
}
static LRESULT CALLBACK szerk_ablak(HWND w, UINT u, WPARAM p, LPARAM l)
{
    switch (u) {
    case WM_CLOSE: gSkesz = 1; return 0;
    case WM_CTLCOLORSTATIC: if ((HWND)l == sh[B_HIBA]) { SetTextColor((HDC)p, RGB(179, 38, 30)); SetBkMode((HDC)p, TRANSPARENT); return (LRESULT)GetSysColorBrush(COLOR_BTNFACE); } break;
    case WM_NOTIFY: { NMHDR *n = (NMHDR *)l;
        if (n->hwndFrom == sl && n->code == LVN_KEYDOWN) { WORD v = ((NMLVKEYDOWN *)l)->wVKey; if (v == 'A' && GetKeyState(VK_CONTROL) < 0) ListView_SetItemState(sl, -1, LVIS_SELECTED, LVIS_SELECTED); if (v == VK_DELETE) skivesz(); }
        return 0; }
    case WM_COMMAND:
        if (LOWORD(p) == IDCANCEL) gSkesz = 1;
        if (LOWORD(p) == B_ATIR) satir();
        if (LOWORD(p) == B_KIVESZ) skivesz();
        if (LOWORD(p) == IDOK) {
            int i, n, *b, j; wchar_t t[20];
            for (j = 0; j < 5; j++) { GetWindowTextW(sh[B_LETSZ + j], t, 20); if (t[0] && ListView_GetSelectedCount(sl)) { satir(); GetWindowTextW(sh[B_HIBA], t, 20); if (t[0] && ListView_GetSelectedCount(sl) && wcsncmp(t, L"Egy egy", 7)) return 0; break; } }      /* beirt, de meg at nem vett ertek */
            i = sh[B_TISZT] ? ComboBox_GetCurSel(sh[B_TISZT]) : -1; if (i >= 0) sTab = (int)ComboBox_GetItemData(sh[B_TISZT], i);
            if (!(b = m_atir(&m, sO, sI, sTab, sR, sKi, &n)) || !cserel(b, n)) { shiba(L"Nem sikerült átírni a sereget."); return 0; }
            gSok = gSkesz = 1;
        }
        return 0;
    }
    return DefWindowProcW(w, u, p, l);
}
static HWND suj(int id, const wchar_t *o, const wchar_t *t, DWORD st, DWORD ex, int x, int y, int w, int h)
{ HWND c = CreateWindowExW(ex, o, t, WS_CHILD | WS_VISIBLE | st, S(x), S(y), S(w), S(h), gS, (HMENU)(INT_PTR)id, gI, NULL); SendMessageW(c, WM_SETFONT, (WPARAM)gF, 0); if (id > 2 && id < 24) sh[id] = c; return c; }
static int szerkeszto_ablak(int o, int i)
{
    RECT r = { 0, 0, S(700), S(500) }, g; MSG q; wchar_t b[500]; int k; SEREG s; HWND c; static const wchar_t *const en[5] = { L"Létszám", L"Morál", L"Készenlét", L"Tapasztalat", L"Ellátmány" };
    mintak_be(); m_sereg(&m, o, i, &s); sO = dO = o; sI = i; sTab = s.tab; gSok = gSkesz = 0; sR = malloc(m.NU[o] * m.f->RU * sizeof(int) + 4); sKi = calloc(m.NU[o] + 1, 1); if (!sR || !sKi) { free(sR); free(sKi); return 0; }
    memcpy(sR, m.a + m.U[o], m.NU[o] * m.f->RU * sizeof(int)); _snwprintf(b, 499, L"Sereg szerkesztése: %ls – %ls%ls", tabnev(o, s.tab), oldal(o), s.or ? L" (várőrség)" : L""); b[499] = 0;
    AdjustWindowRectEx(&r, WS_POPUP | WS_CAPTION | WS_SYSMENU, FALSE, WS_EX_DLGMODALFRAME); GetWindowRect(gW, &g); memset(sh, 0, sizeof sh);
    gS = CreateWindowExW(WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT, L"HortonSereg", b, WS_POPUP | WS_CAPTION | WS_SYSMENU, (g.left + g.right - r.right + r.left) / 2, (g.top + g.bottom - r.bottom + r.top) / 2, r.right - r.left, r.bottom - r.top, gW, NULL, gI, NULL);
    suj(0, L"STATIC", L"Tábornok:", SS_CENTERIMAGE, 0, 14, 12, 80, 24);
    if (s.or) suj(0, L"STATIC", L"A várőrség parancsnoka nem cserélhető.", SS_CENTERIMAGE, 0, 98, 12, 400, 24); else { dh[D_TISZT] = suj(B_TISZT, L"COMBOBOX", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_SORT, 0, 98, 12, 588, 400); dtisztek(s.tab); }
    sl = suj(B_LISTA, WC_LISTVIEWW, L"", WS_TABSTOP | LVS_REPORT | LVS_SHOWSELALWAYS, WS_EX_CLIENTEDGE, 14, 48, 672, 290); ListView_SetExtendedListViewStyle(sl, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);
    oszlop(sl, 0, L"Egység", 286, 0); for (k = 0; k < 5; k++) oszlop(sl, k + 1, en[k], k == 1 ? 54 : k == 3 ? 84 : 72, 1);
    c = suj(B_OSSZ, L"STATIC", L"", SS_CENTERIMAGE, 0, 14, 342, 672, 24); SendMessageW(c, WM_SETFONT, (WPARAM)gFv, 0);
    for (k = 0; k < 5; k++) { static const int x[5] = { 14, 126, 222, 340, 468 }, w[5] = { 54, 40, 62, 74, 66 }, m2[5] = { 48, 40, 40, 40, 40 }; suj(0, L"STATIC", en[k], SS_CENTERIMAGE, 0, x[k], 374, w[k], 24); suj(B_LETSZ + k, L"EDIT", L"", WS_TABSTOP | ES_NUMBER | ES_RIGHT, WS_EX_CLIENTEDGE, x[k] + w[k] + 2, 374, m2[k], 24); }
    suj(B_ATIR, L"BUTTON", L"Átírás", WS_TABSTOP, 0, 592, 373, 94, 26); suj(B_HIBA, L"STATIC", L"", 0, 0, 14, 408, 560, 36); suj(B_KIVESZ, L"BUTTON", L"Kivétel", WS_TABSTOP, 0, 592, 405, 94, 26);
    c = suj(IDOK, L"BUTTON", L"Kész", WS_TABSTOP | BS_DEFPUSHBUTTON, 0, 478, 456, 100, 32); SendMessageW(c, WM_SETFONT, (WPARAM)gFv, 0); suj(IDCANCEL, L"BUTTON", L"Mégse", WS_TABSTOP, 0, 586, 456, 100, 32);
    slista(); EnableWindow(gW, FALSE); ShowWindow(gS, SW_SHOW); SetFocus(sl);
    while (!gSkesz && GetMessageW(&q, NULL, 0, 0) > 0) if (!IsDialogMessageW(gS, &q)) { TranslateMessage(&q); DispatchMessageW(&q); }
    EnableWindow(gW, TRUE); DestroyWindow(gS); gS = NULL; free(sR); free(sKi); sR = NULL; sKi = NULL; SetForegroundWindow(gW); return gSok;
}

/* ---- muveletek */
static int cserel(int *b, int n) { MENTES u; if (m_ertelmez(&u, b, n) != M_OK) { free(b); return 0; } free(gA); gA = b; m = u; return 1; }
static void frissit_mindent(void) { int o = gKo, i = gKi; kitolt(); latszik(); modosult(); if (o >= 0) sereg_kijelol(o, i); else terkep_rajz(); }
static void uj_sereg_ide(int x, int y)
{
    int h[2], o, k, v; long d, leg = 1L << 30; SEREG s; int kezd = 0; wchar_t nev[430], hl[420];
    gUjMod = 0; terkep_rajz();
    for (o = 0; o < 2; o++) h[o] = m_mehet(&m, o, -1, x, y, gTer[FX], var());
    if (h[0] != H_OK && h[1] != H_OK) { allapot(0, L"Ide nem kerülhet sereg: %ls.", mozgat_uzenet(h[0])); return; }
    if ((v = varos_itt(x, y)) >= 0) kezd = m_gazda(&m, v) == 2; else for (o = 0; o < 2; o++) for (k = 0; k < m.NA[o]; k++) { m_sereg(&m, o, k, &s); d = (long)(s.x - x) * (s.x - x) + (long)(s.y - y) * (s.y - y); if (d < leg) { leg = d; kezd = o; } }
    if (h[kezd] != H_OK) kezd = !kezd;
    if (!parbeszed(kezd, -1, x, y)) { allapot(1, L"Nem vettél fel új sereget."); return; }
    frissit_mindent(); m_sereg(&m, gKo, gKi, &s); hely(&s, hl); lstrcpynW(nev, tabnev(gKo, s.tab), 420); allapot(1, L"%ls új serege: %ls. A Mentés gombbal kerül be a játékba.", nev, hl);
}
static int egy_kijelolt(void) { if (gKo < 0 || kijelolt(hw[K_SL]) > 1) { allapot(0, L"Előbb jelölj ki egy sereget."); return 0; } return 1; }
static void uj_egysegek(void)
{
    SEREG s; if (!egy_kijelolt()) return;
    if (van_seregben_db(gKo, gKi) >= MAX_SEREGBEN) { allapot(0, L"Ebben a seregben már %d egység van, több nem fér bele.", MAX_SEREGBEN); return; }
    m_sereg(&m, gKo, gKi, &s); if (!parbeszed(gKo, gKi, s.x, s.y)) return;
    frissit_mindent(); allapot(1, L"%ls serege új egységeket kapott. A Mentés gombbal kerül be a játékba.", tabnev(gKo, s.tab));
}
static void sereg_torol(void)
{
    int n, *b, o = gKo, i = gKi; SEREG s; wchar_t nev[430]; if (!egy_kijelolt()) return;
    m_sereg(&m, o, i, &s); lstrcpynW(nev, tabnev(o, s.tab), 420);
    if (s.or) { allapot(0, L"A várőrség a városhoz tartozik, nem törölhető."); return; }
    if (uzenet(MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2, L"Töröljem %ls seregét?\n\nGyalogos: %d, lovas: %d, ágyú: %d.\nA tábornok később új sereget kaphat.", nev, s.letsz[1], s.letsz[0], s.letsz[2]) != IDYES) return;
    if (!(b = m_torol(&m, o, i, &n)) || !cserel(b, n)) { allapot(0, L"Nem sikerült törölni a sereget."); return; }
    if (gEredeti[o]) memmove(gEredeti[o] + i, gEredeti[o] + i + 1, (m.NA[o] - i) * sizeof *gEredeti[o]);
    gKo = -1; frissit_mindent(); allapot(1, L"%ls serege törölve. A Mentés gombbal kerül be a játékba.", nev);
}
static void sereg_szerk(void)
{
    SEREG s; if (!egy_kijelolt()) return;
    if (!van_seregben_db(gKo, gKi)) { allapot(0, L"Ebben a seregben nincs egység. Az Egység hozzáadása gombbal tehetsz bele."); return; }
    if (!szerkeszto_ablak(gKo, gKi)) return;
    frissit_mindent(); m_sereg(&m, gKo, gKi, &s); allapot(1, L"%ls serege átírva. A Mentés gombbal kerül be a játékba.", tabnev(gKo, s.tab));
}
