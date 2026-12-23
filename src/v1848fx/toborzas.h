/* Toborzas meglevo seregbe (Pro Libertate v1.2, v1.50, v1.70) - Copyright (c) 2026 Szilvasi David, MIT License.
   A jatek toborzo kepernyoje az elso egyseghez mindig tabornokot kuld, ezert mindig uj sereg jon letre. A motor viszont
   tud meglevo seregbe is toborozni (a gepi ellenfel igy teszi): ha a parancsban nincs tabornok, az egyseg a varosban allo,
   frissen toborzott egyseget tartalmazo sereghez kerul. Itt az elso egyseg elott megkerdezzuk, melyik seregbe menjen.
   Csak akkor mukodik, ha a jatek mappajaban a Horton-javitas.ini [ProLibertate] ToborzasSeregbe=1 (a telepito irja). */

typedef struct {
    DWORD size_of_image;
    DWORD tob_hiv[2], tob;        /* a "Toboroz" gomb es a dupla kattintas hivasa, es a hivott fuggveny */
    DWORD csere_hiv[2], csere;    /* tabornokcsere ugyanigy */
    DWORD par_hiv, par, vissza;   /* a toborzas parancsanak kuldese; ide terunk vissza, ha megsem */
    DWORD lista, frissit, felirat;/* seregek egy mezon; az uj had tabornokanak kiirasa; TControl.SetText */
    DWORD tipus1;                 /* jne: az 1-es tipusu egyseg mindig kulon seregbe kerulne */
    DWORD oldal, sereg, seregdb, egyseg, tabornok, halo1, halo2, orszag, nyelv;    /* mutatok valtozokra */
    int eo, el, ekoz;             /* egysegek: egy oldal es egy rekord hossza, a rekordok kezdete */
} tob_cfg;
static const tob_cfg tobk[] = {
    { 0x5EE000, { 0x547d57, 0x547d63 }, 0x547978, { 0x548e8b, 0x548e97 }, 0x547dfc, 0x547b2a, 0x584a74, 0x547b65,
      0x57ed0c, 0x5469f0, 0x4646bc, 0x522fd3,
      0x5a9918, 0x5a9570, 0x5a97bc, 0x5a97c8, 0x5a969c, 0x5a96d0, 0x5a9d38, 0x5a98a8, 0x5a9f68, 0x6a40 * 8, 0x22 * 8, 0x35300 },
    { 0x63A000, { 0x564c67, 0x564c7f }, 0x564764, { 0x565f8b, 0x565fa3 }, 0x564d50, 0x564980, 0x585c80, 0x5649c6,
      0x55405c, 0x5635d0, 0x4619c0, 0x51ccd6,
      0x5d88d4, 0x5d84fc, 0x5d8760, 0x5d876c, 0x5d863c, 0x5d8670, 0x5d8d28, 0x5d885c, 0x5d8f80, 0x6bd0 * 8, 0x45 * 4, 0x35f80 },
    { 0x668000, { 0x568427, 0x56843f }, 0x567f24, { 0x569853, 0x56986b }, 0x5685b4, 0x568140, 0x58b2cc, 0x568186,
      0x557720, 0x566d5c, 0x461fb4, 0x51f2b8,
      0x5e18fc, 0x5e151c, 0x5e1780, 0x5e1790, 0x5e165c, 0x5e1690, 0x5e1d60, 0x5e1884, 0x5e1fb8, 0x6bd0 * 8, 0x45 * 4, 0x35f80 },
};
static const tob_cfg *T;

/* a TToborozForm mezoi mindharom valtozatban ugyanott vannak */
#define F_TAB   0x3ec             /* az uj had tabornoka */
#define F_DB    0x7fc             /* ennyi egyseget toborzott eddig ez az ablak */
#define F_CGOMB 0x3b8             /* Csere gomb */
#define F_CFEL  0x3bc             /* Csere felirat */
#define F_UJHAD 0x3cc             /* "Uj had" felirat */
#define MI(p, o) (*(int *)((BYTE *)(p) + (o)))
#define GI(v) (**(int **)(v))
#define TELE 50                   /* ennel nagyobb seregbe a motor sem toboroz */

static BYTE *t_sereg(int o, int i)     /* i: 1-tol */
{ return *(BYTE **)T->sereg + o * 0x60ae * 8 + i * 0x63 * 8 - 0x30888; }
static BYTE *t_egyseg(int o, int i)
{ return *(BYTE **)T->egyseg + o * T->eo + i * T->el - T->ekoz; }
/* seregrekord: +24h tabornok, +64h egysegek szama, +0DCh+4*k az egysegek sorszama (k: 1-tol)
   egysegrekord: osztaly, letszam, "frissen toborzott" jelzo */
#define S_TAB 0x24
#define S_DB  0x64
#define S_EGY(k) (0xDC + 4 * (k))
#define E_OSZT  0x58
#define E_LETSZ 0x94
#define E_FRISS 0xB4

/* Delphi register hivas: eax, edx, ecx, a tobbi a vermen */
static int dhiv(DWORD f, int a, int d, int c, int n, int s)
{
    int r;
    __asm__ volatile ("testl %5,%5\n\tjz 1f\n\tpushl %6\n1:\tcall *%4\n"
        : "=a"(r), "+d"(d), "+c"(c) : "0"(a), "S"(f), "D"(n), "b"(s) : "memory", "cc");
    return r;
}

static struct { void *form; int db, sereg, ujtab; } te;      /* sereg: a kivalasztott meglevo sereg, 0 = uj */
static void *t_form;

/* ---- valaszto ablak ---- */
typedef struct { int sereg; wchar_t nev[80], adat[120]; int tele; } TSOR;
static TSOR ts[101];
static int tn, tk, tel, tlat, tvege, tered, thu;
static HFONT tf[3];
#define T_SZ 460
#define T_SOR 46
#define T_FEJ 62
#define T_LAB 52
#define T_MAXSOR 8
static void t_szin(HDC dc, RECT r, COLORREF c) { HBRUSH b = CreateSolidBrush(c); FillRect(dc, &r, b); DeleteObject(b); }
static void t_ker(HDC dc, RECT r, COLORREF c) { HBRUSH b = CreateSolidBrush(c); FrameRect(dc, &r, b); DeleteObject(b); }
static RECT t_sor(int i) { RECT r = { 16, T_FEJ + (i - tel) * T_SOR, T_SZ - 16, T_FEJ + (i - tel + 1) * T_SOR - 4 }; return r; }
static RECT t_megse(int h) { RECT r = { T_SZ / 2 - 60, h - 42, T_SZ / 2 + 60, h - 14 }; return r; }
static void t_irs(HDC dc, const wchar_t *s, RECT r, int f, COLORREF c, UINT m)
{
    SelectObject(dc, tf[f]); SetTextColor(dc, c); SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, s, -1, &r, m | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
}
static void t_rajz(HWND w, HDC hdc)
{
    RECT k, r; int i; HDC dc = CreateCompatibleDC(hdc); HBITMAP b, rb; HGDIOBJ rf;
    GetClientRect(w, &k);
    b = CreateCompatibleBitmap(hdc, k.right, k.bottom); rb = SelectObject(dc, b); rf = SelectObject(dc, tf[0]);
    t_szin(dc, k, RGB(74, 44, 34));
    r = k; for (i = 0; i < 4; i++) { t_ker(dc, r, i == 1 || i == 2 ? RGB(201, 168, 92) : RGB(96, 72, 30)); InflateRect(&r, -1, -1); }
    SetRect(&r, 16, 10, T_SZ - 16, 38);
    t_irs(dc, thu ? L"Melyik seregbe ker\u00fclj\u00f6n?" : L"Which army should it join?", r, 0, RGB(240, 206, 122), DT_CENTER);
    SetRect(&r, 16, 36, T_SZ - 16, 56);
    t_irs(dc, thu ? L"Az itt toborzott egys\u00e9gek ide ker\u00fclnek." : L"Units recruited here will go to this army.", r, 2, RGB(222, 204, 184), DT_CENTER);
    for (i = tel; i < tn && i < tel + tlat; i++) {
        COLORREF c = ts[i].tele ? RGB(120, 108, 98) : RGB(60, 22, 14);
        r = t_sor(i);
        t_szin(dc, r, ts[i].tele ? RGB(168, 154, 142) : i == tk ? RGB(236, 208, 150) : RGB(214, 188, 168));
        t_ker(dc, r, i == tk && !ts[i].tele ? RGB(201, 168, 92) : RGB(120, 84, 62));
        r.left += 12; r.right -= 10; r.bottom = r.top + 24; t_irs(dc, ts[i].nev, r, 1, c, DT_LEFT);
        r.top += 20; r.bottom = r.top + 20; t_irs(dc, ts[i].adat, r, 2, c, DT_LEFT);
    }
    if (tn > tlat) {                          /* gorgetosav-jelzes */
        int m = tlat * T_SOR - 4, h = m * tlat / tn;
        SetRect(&r, T_SZ - 12, T_FEJ + m * tel / tn, T_SZ - 8, T_FEJ + m * tel / tn + h); t_szin(dc, r, RGB(201, 168, 92));
    }
    r = t_megse(k.bottom); t_szin(dc, r, RGB(112, 40, 28)); t_ker(dc, r, RGB(201, 168, 92));
    t_irs(dc, thu ? L"M\u00e9gsem" : L"Cancel", r, 1, RGB(240, 206, 122), DT_CENTER);
    BitBlt(hdc, 0, 0, k.right, k.bottom, dc, 0, 0, SRCCOPY);
    SelectObject(dc, rf); SelectObject(dc, rb); DeleteObject(b); DeleteDC(dc);
}
static void t_lep(HWND w, int d)
{
    int i = tk;
    do i += d; while (i >= 0 && i < tn && ts[i].tele);
    if (i < 0 || i >= tn) return;
    tk = i; if (tk < tel) tel = tk; if (tk >= tel + tlat) tel = tk - tlat + 1;
    InvalidateRect(w, NULL, FALSE);
}
static void t_kesz(int e) { tered = e; tvege = 1; }
static int t_hol(int x, int y)
{
    POINT p = { x, y }; int i; RECT r;
    for (i = tel; i < tn && i < tel + tlat; i++) { r = t_sor(i); if (PtInRect(&r, p)) return i; }
    return -1;
}
static LRESULT CALLBACK t_proc(HWND w, UINT u, WPARAM wp, LPARAM lp)
{
    PAINTSTRUCT ps; RECT k; POINT p; int i;
    switch (u) {
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: BeginPaint(w, &ps); t_rajz(w, ps.hdc); EndPaint(w, &ps); return 0;
    case WM_SETCURSOR: SetCursor(LoadCursorA(NULL, (LPCSTR)IDC_ARROW)); return TRUE;
    case WM_MOUSEMOVE:
        i = t_hol((short)LOWORD(lp), (short)HIWORD(lp));
        if (i >= 0 && i != tk && !ts[i].tele) { tk = i; InvalidateRect(w, NULL, FALSE); }
        return 0;
    case WM_LBUTTONUP:
        p.x = (short)LOWORD(lp); p.y = (short)HIWORD(lp); GetClientRect(w, &k); k = t_megse(k.bottom);
        if (PtInRect(&k, p)) t_kesz(-1);
        else if ((i = t_hol(p.x, p.y)) >= 0 && !ts[i].tele) t_kesz(ts[i].sereg);
        return 0;
    case WM_MOUSEWHEEL:
        i = tel + ((short)HIWORD(wp) > 0 ? -1 : 1);
        if (i >= 0 && i + tlat <= tn) { tel = i; InvalidateRect(w, NULL, FALSE); }
        return 0;
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) t_kesz(-1);
        else if (wp == VK_RETURN || wp == VK_SPACE) t_kesz(ts[tk].sereg);
        else if (wp == VK_UP) t_lep(w, -1);
        else if (wp == VK_DOWN) t_lep(w, 1);
        return 0;
    case WM_CLOSE: t_kesz(-1); return 0;
    }
    return DefWindowProcW(w, u, wp, lp);
}
/* vissza: seregsorszam, 0 = uj sereg, -1 = megsem */
static int t_kerdez(void)
{
    static ATOM oszt; HWND gazda = GetActiveWindow(), w; RECT g; MSG m; int h, x, y, i, kilep = 0;
    HINSTANCE hi = GetModuleHandleA("v1848fx.dll");
    static const struct { int m, v; } b[3] = { { 23, FW_BOLD }, { 18, FW_BOLD }, { 15, FW_NORMAL } };
    if (!oszt) {
        WNDCLASSW c; ZeroMemory(&c, sizeof c);
        c.lpfnWndProc = t_proc; c.hInstance = hi; c.lpszClassName = L"HortonToborzas";
        oszt = RegisterClassW(&c);
    }
    for (i = 0; i < 3; i++) tf[i] = CreateFontW(-b[i].m, 0, 0, 0, b[i].v, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, i == 2 ? L"Verdana" : L"Georgia");
    tlat = tn < T_MAXSOR ? tn : T_MAXSOR; tel = 0; tvege = 0; tered = -1;
    for (tk = 0; tk < tn - 1 && ts[tk].tele; tk++) ;
    if (tk >= tlat) tel = tk - tlat + 1;
    h = T_FEJ + tlat * T_SOR + T_LAB;
    if (!gazda || !GetWindowRect(gazda, &g)) SetRect(&g, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
    x = (g.left + g.right - T_SZ) / 2; y = (g.top + g.bottom - h) / 2; if (y < 0) y = 0;
    w = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"HortonToborzas", L"", WS_POPUP, x, y, T_SZ, h, gazda, NULL, hi, NULL);
    if (w) {
        if (gazda) EnableWindow(gazda, FALSE);
        ShowWindow(w, SW_SHOW); SetForegroundWindow(w); SetFocus(w);
        while (!tvege && (i = GetMessageW(&m, NULL, 0, 0)) != -1) {
            if (!i) { kilep = 1; break; }
            if (m.message == WM_KEYDOWN && m.hwnd != w) m.hwnd = w;
            TranslateMessage(&m); DispatchMessageW(&m);
        }
        if (gazda) { EnableWindow(gazda, TRUE); SetActiveWindow(gazda); }
        DestroyWindow(w);
        if (kilep) PostQuitMessage((int)m.wParam);
    } else tered = 0;                         /* nem sikerult ablakot nyitni: marad az eredeti mukodes */
    for (i = 0; i < 3; i++) DeleteObject(tf[i]);
    return tered;
}

/* ---- a jatek adatai ---- */
static void t_rovid(const BYTE *p, wchar_t *ki, int n)     /* Pascal ShortString, 1250-es kodlap */
{ int k = MultiByteToWideChar(1250, 0, (const char *)p + 1, p[0], ki, n - 1); ki[k > 0 ? k : 0] = 0; }
static void t_tabnev(int o, int t, wchar_t *ki)
{
    BYTE *g = *(BYTE **)T->tabornok + o * 0xf23 * 8 + t * 0x1f * 4; wchar_t a[40], b[40];
    t_rovid(g - 0x7978, a, 40); t_rovid(g - 0x7968, b, 40);     /* vezeteknev, keresztnev */
    if (GI(T->orszag) == 2 && o == 1 && GI(T->nyelv) == 1) wsprintfW(ki, L"%s %s", a, b); else wsprintfW(ki, L"%s %s", b, a);
}
static int t_osszegyujt(int o, int *xy, int ujtab)
{
    int l[100], i, k, hely = 0; wchar_t n[80];
    ZeroMemory(l, sizeof l); tn = 0; thu = T->size_of_image == 0x5EE000 || GI(T->nyelv) == 1;
    dhiv(T->lista, o, (int)xy, 1, 1, (int)l);
    for (i = 0; i < 99 && l[i] > 0; i++) {
        BYTE *s = t_sereg(o, l[i]); int db = MI(s, S_DB), f[3] = { 0, 0, 0 }; TSOR *t = &ts[tn];
        if (db < 1 || db > 100) continue;
        for (k = 1; k <= db; k++) {
            int e = MI(s, S_EGY(k)), c;
            if (e < 1 || e > 800) continue;
            c = MI(t_egyseg(o, e), E_OSZT); if (c >= 1 && c <= 3) f[c - 1] += MI(t_egyseg(o, e), E_LETSZ);
        }
        t->sereg = l[i]; t->tele = db >= TELE; if (!t->tele) hely++;
        t_tabnev(o, MI(s, S_TAB), t->nev);
        wsprintfW(t->adat, thu ? L"%d lovas, %d gyalogos, %d \u00e1gy\u00fa \u2013 %d egys\u00e9g%s" : L"%d cavalry, %d infantry, %d cannons \u2013 %d units%s",
                  f[0], f[1], f[2], db, t->tele ? thu ? L" (megtelt)" : L" (full)" : L"");
        tn++;
    }
    ts[tn].sereg = 0; ts[tn].tele = 0; t_tabnev(o, ujtab, n);
    lstrcpyW(ts[tn].nev, thu ? L"\u00daj sereg" : L"New army");
    wsprintfW(ts[tn].adat, thu ? L"Vez\u00e9re: %s" : L"Leader: %s", n);
    tn++;
    return hely;
}
/* A celsereg egyik egyseget "frissen toborzottnak" jeloljuk, a tobbit nem: a motor ez alapjan valaszt */
static BYTE *t_jelol(int o, int s)
{
    int i; BYTE *e;
    for (i = 1; i <= 800; i++) t_egyseg(o, i)[E_FRISS] = 0;
    e = t_egyseg(o, MI(t_sereg(o, s), S_EGY(1))) + E_FRISS; *e = 1;
    return e;
}
static void t_enged(void *f, int mezo, int be)      /* TControl.SetEnabled */
{
    void *c = *(void **)((BYTE *)f + mezo);
    if (c) dhiv(*(DWORD *)(*(BYTE **)c + 0x64), (int)c, be, 0, 0, 0);
}
/* a jobb oldali resz: a cel sereg, vagy (ha kozben megtelt) az uj had */
typedef struct { int ref, len; char s[16]; } DSZ;        /* Delphi AnsiString allando */
static void t_kiir(void *f, int tab, int uj)
{
    static DSZ sz[4] = { { -1, 8, "C\xe9lsereg" }, { -1, 6, "Target" }, { -1, 6, "\xdaj had" }, { -1, 8, "New army" } };
    MI(f, F_TAB) = tab;
    dhiv(T->frissit, (int)f, 0, 0, 0, 0);
    dhiv(T->felirat, MI(f, F_UJHAD), (int)sz[(uj ? 2 : 0) + !thu].s, 0, 0, 0);
    t_enged(f, F_CGOMB, uj); t_enged(f, F_CFEL, uj);
}

/* c: a parancs (15h, x, y, oldal, tipus, tabornok). 0 = megsem */
static int __cdecl t_parancs(int *c)
{
    void *f = t_form; int o = c[3], uj = 0, tele = 0, cel, v; BYTE *jel = NULL, *t1; DWORD r;
    if (c[0] != 0x15 || o < 1 || o > 2 || !f || **(BYTE **)T->halo1 || GI(T->halo2) == 1) {   /* halozati jatek: valtozatlan */
        dhiv(T->par, (int)c, 0, 0, 0, 0); return 1;
    }
    if (!MI(f, F_DB)) { te.sereg = 0; te.ujtab = MI(f, F_TAB); }
    else if (te.sereg && MI(t_sereg(o, te.sereg), S_DB) >= TELE) { c[5] = te.ujtab; tele = 1; }   /* kozben megtelt */
    if (c[5] > 0 && (t_osszegyujt(o, c + 1, c[5]) > 0 || tele)) {
        if ((v = t_kerdez()) < 0) return 0;
        te.sereg = v; uj = v > 0;
        if (uj) c[5] = 0;
    }
    if (te.sereg) jel = t_jelol(o, te.sereg);
    cel = te.sereg ? MI(t_sereg(o, te.sereg), S_DB) : 0;
    t1 = (BYTE *)T->tipus1;
    if (c[5] == 0) { VirtualProtect(t1, 1, PAGE_EXECUTE_READWRITE, &r); *t1 = 0xEB; }
    dhiv(T->par, (int)c, 0, 0, 0, 0);
    if (c[5] == 0) { *t1 = 0x75; VirtualProtect(t1, 1, r, &r); }
    if (jel && MI(t_sereg(o, te.sereg), S_DB) > cel) *jel = 0;       /* innentol az uj egyseg a jelzett */
    if (uj) t_kiir(f, MI(t_sereg(o, te.sereg), S_TAB), 0);
    else if (tele) t_kiir(f, te.ujtab, 1);
    return 1;
}
/* Meglevo seregnel a Csere a legutolso sereg tabornokat valtana le, ezert ilyenkor nincs. 1 = tiltva */
static int __cdecl t_csere(void *f)
{
    if (te.sereg && f == t_form && MI(f, F_DB) > 0) { MessageBeep(MB_ICONEXCLAMATION); return 1; }
    return 0;
}
static DWORD t_ugr_tob, t_ugr_csere, t_ugr_vissza;
static void __cdecl t_megjegyez(void *f) { t_form = f; }
__attribute__((naked)) static void h_tob(void)
{ __asm__ volatile ("pushl %%eax\n\tpushl %%eax\n\tcall %P0\n\taddl $4,%%esp\n\tpopl %%eax\n\tjmp *%1" :: "i"(t_megjegyez), "m"(t_ugr_tob)); }
__attribute__((naked)) static void h_csere(void)
{ __asm__ volatile ("pushl %%eax\n\tpushl %%eax\n\tcall %P0\n\taddl $4,%%esp\n\ttestl %%eax,%%eax\n\tpopl %%eax\n\tjnz 1f\n\tjmp *%1\n1:\tret" :: "i"(t_csere), "m"(t_ugr_csere)); }
__attribute__((naked)) static void h_par(void)
{ __asm__ volatile ("pushl %%eax\n\tcall %P0\n\taddl $4,%%esp\n\ttestl %%eax,%%eax\n\tjnz 1f\n\tmovl %1,%%eax\n\tmovl %%eax,(%%esp)\n1:\tret" :: "i"(t_parancs), "m"(t_ugr_vissza)); }

static int t_hivas(DWORD va, DWORD cel) { return *(BYTE *)va == 0xE8 && va + 5 + *(DWORD *)(va + 1) == cel; }
static void t_atir(DWORD va, void *uj)
{
    DWORD r;
    if (!VirtualProtect((void *)va, 5, PAGE_EXECUTE_READWRITE, &r)) return;
    *(DWORD *)(va + 1) = (DWORD)uj - va - 5;
    VirtualProtect((void *)va, 5, r, &r);
}
static void toborzas_indul(DWORD meret)
{
    char u[MAX_PATH], *p; int i;
    for (i = 0; i < (int)(sizeof tobk / sizeof tobk[0]) && tobk[i].size_of_image != meret; i++) ;
    if (i == sizeof tobk / sizeof tobk[0]) return;
    GetModuleFileNameA(NULL, u, MAX_PATH - 20);
    for (p = u + lstrlenA(u); p > u && p[-1] != '\\'; p--) ;
    lstrcpyA(p, "Horton-javitas.ini");
    if (GetPrivateProfileIntA("ProLibertate", "ToborzasSeregbe", 0, u) != 1) return;
    T = &tobk[i];
    /* csak akkor nyulunk hozza, ha minden a vart helyen van */
    if (!t_hivas(T->tob_hiv[0], T->tob) || !t_hivas(T->tob_hiv[1], T->tob) || !t_hivas(T->csere_hiv[0], T->csere) ||
        !t_hivas(T->csere_hiv[1], T->csere) || !t_hivas(T->par_hiv, T->par) || *(BYTE *)T->tipus1 != 0x75) { T = NULL; return; }
    t_ugr_tob = T->tob; t_ugr_csere = T->csere; t_ugr_vissza = T->vissza;
    t_atir(T->tob_hiv[0], (void *)h_tob); t_atir(T->tob_hiv[1], (void *)h_tob);
    t_atir(T->csere_hiv[0], (void *)h_csere); t_atir(T->csere_hiv[1], (void *)h_csere);
    t_atir(T->par_hiv, (void *)h_par);
    dbglog("toborzas meglevo seregbe: bekapcsolva");
}
