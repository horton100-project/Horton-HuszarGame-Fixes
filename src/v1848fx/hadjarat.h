/* Sajat hadjaratok az 1848-hoz - Copyright (c) 2026 Szilvasi David, MIT License.
   A jatek a 7-nel nagyobb sorszamu hadjaratot is be tudja tolteni (Data\kampany1N.dat, varos1N.dat), a kezdodatumot ilyenkor
   a fajlbol veszi; csak a menubol es a zaro datumbol hianyzik. Itt a hadjaratok listajaba kerul egy uj sor, a nevet, a leirast
   es a datumokat a Data\hadjaratN.ini (UTF-16) adja. Ha nincs ilyen fajl, semmihez nem nyulunk. */
_CRTIMP int __cdecl _snwprintf(wchar_t *, size_t, const wchar_t *, ...);
_CRTIMP int __cdecl swscanf(const wchar_t *, const wchar_t *, ...);
typedef struct {
    DWORD size_of_image, valaszt, valaszt_hiv, szoveg, idoszak, gomb; int gomb_h;   /* a 7 hadjarat valasztoja; a leiras kiirasa; a zaro datum tablaja; Label106Click */
    DWORD szin, kep, felirat;                   /* TFont.SetColor, TPicture.LoadFromFile, TControl.SetText */
    DWORD sorszam, p[8];                        /* mutatok: a hadjarat szama; 500, 200, zaro ev, ho, het, kezdo ev, ho, het */
} had_cfg;
static const had_cfg hadk[] = {
    { 0x3C3000, 0x526c64, 0, 0x5272fc, 0x4e4784, 0x527474, 5, 0x428bdc, 0x42bd38, 0x45b040,
      0x5357d0, { 0x5359e8, 0x5354f4, 0x535868, 0x535898, 0x535af4, 0x5355f4, 0x535630, 0x535878 } },
    { 0x3DB000, 0x54d594, 0, 0x54dd38, 0x5047a4, 0x54df90, 6, 0x42c72c, 0x4302c8, 0x467608,
      0x55d7d4, { 0x55d9ec, 0x55d4f4, 0x55d86c, 0x55d89c, 0x55daf8, 0x55d5f8, 0x55d634, 0x55d87c } },
};
static const had_cfg *H;
#define HAD_JEL 0x1848                          /* az uj felirat Tag mezoje */
#define F_LEIRAS 0x31c
#define F_KEP    0x318
#define F_ALAP   0x398                          /* a ket szin: alap es kijelolt */
#define F_KIJ    0x39c
#define F_MAGYAR  0x35c                          /* magyar oldal: jatekos */
static int had_lista[32], had_db;
static wchar_t had_ut[MAX_PATH];

static void had_ini(int n, const wchar_t *kulcs, wchar_t *b, int m)
{
    wchar_t f[MAX_PATH + 40]; _snwprintf(f, MAX_PATH + 39, L"%lsData\\hadjarat%d.ini", had_ut, n); f[MAX_PATH + 39] = 0;
    GetPrivateProfileStringW(L"Hadjarat", kulcs, L"", b, m, f);
}
/* sajat nyelvu ertek; a jatek betukeszlete az o" es u" helyen a @ es a $ jelet rajzolja ki magyarul */
static void had_szoveg(int n, const wchar_t *kulcs, wchar_t *b, int m)
{
    wchar_t k[40]; b[0] = 0;
    if (!is_hungarian()) { _snwprintf(k, 40, L"%lsEn", kulcs); had_ini(n, k, b, m); }
    if (!b[0]) had_ini(n, kulcs, b, m);
}
static int had_van(int n)
{
    static const wchar_t *const f[] = { L"%lsData\\kampany1%d.dat", L"%lsData\\varos1%d.dat", L"%lsData\\hadjarat%d.ini" }; wchar_t u[MAX_PATH + 40]; int i;
    for (i = 0; i < 3; i++) { _snwprintf(u, MAX_PATH + 39, f[i], had_ut, n); u[MAX_PATH + 39] = 0; if (GetFileAttributesW(u) == INVALID_FILE_ATTRIBUTES) return 0; }
    return 1;
}
/* Delphi AnsiString allando: hivatkozasszam (-1), hossz, szoveg */
static struct { int ref, len; char s[2000]; } had_str;
static int had_ansi(const wchar_t *w)
{
    int l = WideCharToMultiByte(1250, 0, w, -1, had_str.s, sizeof had_str.s - 1, NULL, NULL); if (l < 1) l = 1;
    had_str.s[l - 1] = 0; had_str.ref = -1; had_str.len = l - 1; return (int)had_str.s;
}
static void had_felirat(void *c, const wchar_t *w) { dhiv(H->felirat, (int)c, had_ansi(w), 0, 0, 0); }
static void had_szin(BYTE *f, void *cimke, int szin) { dhiv(H->szin, MI(cimke, 0x68), MI(f, szin), 0, 0, 0); }
/* az uj felirat: az urlap komponensei kozt a Tag alapjan (TComponent: +0Ch Tag, +10h a komponensek TList-je) */
static void *had_cimke(BYTE *f)
{
    BYTE *l = *(BYTE **)(f + 0x10), **t; int i, n; if (!l) return NULL;
    t = *(BYTE ***)(l + 4); n = MI(l, 8);
    for (i = 0; i < n; i++) if (MI(t[i], 0xC) == HAD_JEL) return t[i];
    return NULL;
}
static int had_datum(int n, const wchar_t *k, int *d)
{ wchar_t b[40]; had_ini(n, k, b, 40); return swscanf(b, L"%d.%d.%d", d, d + 1, d + 2) == 3 && d[0] >= 1848 && d[0] <= 1850 && d[1] >= 1 && d[1] <= 12 && d[2] >= 1 && d[2] <= 4; }
/* a menusor felirata: egy hadjaratnal, vagy ha mar valasztottak, a neve */
static void had_sornev(int n, wchar_t *b)
{
    wchar_t *p; b[0] = 0; if (n) had_szoveg(n, L"Nev", b, 120);
    if (!b[0]) lstrcpyW(b, is_hungarian() ? L"Saj\xe1t hadj\xe1ratok" : L"Custom campaigns");
    if (lstrlenW(b) > 26) lstrcpyW(b + 24, L"...");      /* ennyi fer ki a papirra */
    if (H->size_of_image == 0x3C3000) for (p = b; *p; p++) *p = *p == 0x151 ? '@' : *p == 0x171 ? '$' : *p;
}
static void had_leiras(BYTE *f)
{
    static wchar_t b[2000]; int n = GI(H->sorszam), o = MI(MI(f, F_MAGYAR), 0x68); wchar_t *p;
    o = MI(o, 0x18) == MI(f, F_KIJ);            /* a jatek is a feliratok szinebol olvassa ki a valasztast */
    had_szoveg(n, o ? L"Magyar" : L"Osztrak", b, 2000);
    if (H->size_of_image == 0x3C3000) for (p = b; *p; p++) *p = *p == 0x151 ? '@' : *p == 0x171 ? '$' : *p;
    had_felirat((void *)MI(f, F_LEIRAS), b);
}
static void __cdecl had_kijelol(BYTE *f, int n)
{
    wchar_t b[MAX_PATH]; void *c;
    if (!had_van(n)) n = had_db ? had_lista[0] : 0;
    dhiv(H->valaszt, (int)f, 6, 0, 0, 0);       /* a teljes hadjarat alapertelmezett beallitasai */
    if (n < 8) return;
    GI(H->sorszam) = n; had_szin(f, (void *)MI(f, 0x308), F_ALAP); if ((c = had_cimke(f))) { wchar_t s[120]; had_szin(f, c, F_KIJ); had_sornev(n, s); had_felirat(c, s); }
    had_ini(n, L"Kep", b, MAX_PATH); if (b[0] && GetFileAttributesW(b) != INVALID_FILE_ATTRIBUTES) dhiv(H->kep, MI(MI(f, F_KEP), 0x168), had_ansi(b), 0, 0, 0);
    had_leiras(f);
}
static int __cdecl had_kiir(BYTE *f)            /* 1: kesz, a jateke nem kell */
{
    void *c;
    if (GI(H->sorszam) > 7) { had_leiras(f); return 1; }
    if ((c = had_cimke(f))) { wchar_t s[120]; had_szin(f, c, F_ALAP); if (had_db > 1) { had_sornev(0, s); had_felirat(c, s); } }
    return 0;
}
static void __cdecl had_kattint(BYTE *f)
{
    int n = had_lista[0], i; HMENU m; POINT p; wchar_t b[120];
    if (had_db > 1) {
        m = CreatePopupMenu(); for (i = 0; i < had_db; i++) { had_szoveg(had_lista[i], L"Nev", b, 120); AppendMenuW(m, MF_STRING | (GI(H->sorszam) == had_lista[i] ? MF_CHECKED : 0), had_lista[i], b); }
        GetCursorPos(&p); n = TrackPopupMenu(m, TPM_RETURNCMD | TPM_NONOTIFY, p.x, p.y, 0, GetActiveWindow(), NULL); DestroyMenu(m);
        if (!n) return;
    }
    had_kijelol(f, n);
}
static void __cdecl had_idoszak(int n)
{
    int v[8] = { 500, 200, 1848, 12, 1, 1848, 9, 1 }, i;
    had_datum(n, L"Vege", v + 2); had_datum(n, L"Kezdet", v + 5);
    { wchar_t b[20]; had_ini(n, L"Alap", b, 20); if (b[0] == '1' && b[1] == '5') { v[0] = 250; v[1] = 100; } }       /* a teljes hadjaratbol keszult: annak az allandoi */
    for (i = 0; i < 8; i++) GI(H->p[i]) = v[i];
}
static DWORD had_u_szoveg, had_u_idoszak, had_u_valaszt; static BYTE *had_u_gomb;
__attribute__((naked)) static void hh_valaszt(void)
{ __asm__ volatile ("cmpl $7,%%edx\n\tja 1f\n\tjmp *%1\n1:\tpushl %%edx\n\tpushl %%eax\n\tcall %P0\n\taddl $8,%%esp\n\tret" :: "i"(had_kijelol), "m"(had_u_valaszt)); }
__attribute__((naked)) static void hh_szoveg(void)
{ __asm__ volatile ("pushl %%eax\n\tpushl %%eax\n\tcall %P0\n\taddl $4,%%esp\n\ttestl %%eax,%%eax\n\tpopl %%eax\n\tjnz 1f\n\tjmp *%1\n1:\tret" :: "i"(had_kiir), "m"(had_u_szoveg)); }
__attribute__((naked)) static void hh_idoszak(void)
{ __asm__ volatile ("cmpl $6,%%eax\n\tja 1f\n\tjmp *%1\n1:\tpushl %%eax\n\tcall %P0\n\taddl $4,%%esp\n\tret" :: "i"(had_idoszak), "m"(had_u_idoszak)); }
__attribute__((naked)) static void hh_gomb(void)       /* eax: urlap, edx: a megnyomott felirat */
{ __asm__ volatile ("cmpl %2,0xc(%%edx)\n\tje 1f\n\tjmp *%1\n1:\tpushl %%eax\n\tcall %P0\n\taddl $4,%%esp\n\tret" :: "i"(had_kattint), "m"(had_u_gomb), "i"(HAD_JEL)); }

/* minden hivast atiranyit a kod reszben */
static int had_hivasok(BYTE *kod, DWORD n, DWORD cel, void *uj, int ir)
{
    DWORD i; int db = 0;
    for (i = 0; i + 5 <= n; i++) if (kod[i] == 0xE8 && *(DWORD *)(kod + i + 1) + (DWORD)(kod + i) + 5 == cel) { if (ir) t_atir((DWORD)(kod + i), uj); db++; i += 4; }
    return db;
}
/* ---- az urlap leirasa (TONESETUPFORM eroforras): a sorok kozelebb, es egy uj sor */
static HRSRC had_eroforras; static BYTE *had_urlap; static DWORD had_urlaphossz;
static HGLOBAL (WINAPI *o_LoadResource)(HMODULE, HRSRC);
static DWORD (WINAPI *o_SizeofResource)(HMODULE, HRSRC);
static HGLOBAL WINAPI h_LoadResource(HMODULE m, HRSRC r) { return r && r == had_eroforras ? (HGLOBAL)had_urlap : o_LoadResource(m, r); }
static DWORD WINAPI h_SizeofResource(HMODULE m, HRSRC r) { return r && r == had_eroforras ? had_urlaphossz : o_SizeofResource(m, r); }
static BYTE *had_keres(BYTE *a, DWORD n, const void *m, DWORD k) { DWORD i; for (i = 0; i + k <= n; i++) if (!memcmp(a + i, m, k)) return a + i; return NULL; }
static int had_top(BYTE *blokk, DWORD n, int y)
{
    BYTE *t = had_keres(blokk, n < 80 ? n : 80, "\x03Top", 4); if (!t) return 0;
    if (t[4] == 2 && y < 128) t[5] = (BYTE)y; else if (t[4] == 3) { t[5] = (BYTE)y; t[6] = (BYTE)(y >> 8); } else return 0;
    return 1;
}
static int had_urlap_epit(HMODULE exe)
{
    static const struct { char nev[10]; int y; } sor[] = { { "\x08Label100", 92 }, { "\x08Label101", 120 }, { "\x08Label102", 148 }, { "\x08Label103", 176 }, { "\x08Label104", 204 }, { "\x08Label105", 232 }, { "\x08Label106", 260 }, { "\x08Label107", 316 } };
    HRSRC r = FindResourceA(exe, "TONESETUPFORM", (LPCSTR)RT_RCDATA); BYTE *e, *u, *p, *q, *z, b[700]; DWORD n, k = 0, l; int i, c;
    char fel[400]; wchar_t fw[120]; had_sornev(had_db == 1 ? had_lista[0] : 0, fw); fel[WideCharToMultiByte(CP_UTF8, 0, fw, -1, fel, 399, NULL, NULL)] = 0;
    if (!r || !(e = LockResource(LoadResource(exe, r))) || !(n = SizeofResource(exe, r)) || !(u = VirtualAlloc(NULL, n + 1000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE))) return 0;
    memcpy(u, e, n);
    for (i = 0; i < 8; i++) if (!(p = had_keres(u, n, sor[i].nev, 9)) || !had_top(p, n - (DWORD)(p - u), sor[i].y)) goto hiba;
    /* a "Teljes hadjarat" sor masolata uj nevvel, felirattal es jellel */
    if (!(p = had_keres(u, n, "\x06TLabel\x08Label106", 16)) || !(q = had_keres(p, 600, "\x0dLabel106Click\0\0", 16)) || !(z = had_keres(p, 200, "\x07" "Caption\x14", 9))) goto hiba;
    q += 14; memcpy(b, p, 7); k = 7; memcpy(b + k, "\x0aHortonHadj", 11); k += 11;
    memcpy(b + k, p + 16, z + 9 - (p + 16)); k += (DWORD)(z + 9 - (p + 16)); l = lstrlenA(fel); memcpy(b + k, &l, 4); memcpy(b + k + 4, fel, l); k += 4 + l;
    c = *(int *)(z + 9); z += 13 + c; if (c < 0 || c > 100 || q - z > 400) goto hiba;
    memcpy(b + k, z, q - z); k += (DWORD)(q - z); memcpy(b + k, "\x03Tag\x03\x48\x18\0\0", 9); k += 9;
    if (!had_top(b, k, 288)) goto hiba;
    memmove(q + 2 + k, q + 2, n - (DWORD)(q + 2 - u)); memcpy(q + 2, b, k);
    had_urlap = u; had_urlaphossz = n + k; had_eroforras = r; return 1;
hiba:
    VirtualFree(u, 0, MEM_RELEASE); return 0;
}
/* importalt fuggveny helye nev szerint */
static DWORD had_import(BYTE *b, IMAGE_NT_HEADERS *nt, const char *nev)
{
    IMAGE_IMPORT_DESCRIPTOR *d = (void *)(b + nt->OptionalHeader.DataDirectory[1].VirtualAddress); int i;
    for (; d->Name; d++) {
        DWORD *t = (DWORD *)(b + (d->OriginalFirstThunk ? d->OriginalFirstThunk : d->FirstThunk)); if (lstrcmpiA((char *)b + d->Name, "kernel32.dll") || !d->OriginalFirstThunk) { if (lstrcmpiA((char *)b + d->Name, "kernel32.dll")) continue; }
        if (!d->OriginalFirstThunk) { void *f = (void *)GetProcAddress(GetModuleHandleA("kernel32.dll"), nev); DWORD *a = (DWORD *)(b + d->FirstThunk); for (i = 0; a[i]; i++) if (a[i] == (DWORD)f) return d->FirstThunk + 4 * i; continue; }
        for (i = 0; t[i]; i++) if (!(t[i] & 0x80000000) && !lstrcmpA((char *)b + t[i] + 2, nev)) return d->FirstThunk + 4 * i;
    }
    return 0;
}
static void hadjarat_indul(BYTE *base, IMAGE_NT_HEADERS *nt)
{
    int i, n; wchar_t *p; BYTE *kod = base + 0x1000, *g; DWORD kn = IMAGE_FIRST_SECTION(nt)->Misc.VirtualSize, lr, sr, r;
    for (i = 0; i < (int)(sizeof hadk / sizeof hadk[0]) && hadk[i].size_of_image != nt->OptionalHeader.SizeOfImage; i++) ;
    if (i == sizeof hadk / sizeof hadk[0]) return;
    H = &hadk[i]; GetModuleFileNameW(NULL, had_ut, MAX_PATH); for (p = had_ut + lstrlenW(had_ut); p > had_ut && p[-1] != '\\'; p--) ; *p = 0;
    for (n = 8; n < 100 && had_db < 32; n++) if (had_van(n)) had_lista[had_db++] = n;
    if (!had_db) return;
    g = (BYTE *)H->gomb;
    lr = had_import(base, nt, "LoadResource"); sr = had_import(base, nt, "SizeofResource");
    /* csak akkor nyulunk hozza, ha minden a vart helyen van */
    if (!lr || !sr || had_hivasok(kod, kn, H->valaszt, 0, 0) != 9 || had_hivasok(kod, kn, H->idoszak, 0, 0) != 2 || had_hivasok(kod, kn, H->szoveg, 0, 0) != 5 ||
        memcmp(g, H->gomb_h == 5 ? "\xBA\x06\0\0\0\xE8" : "\x55\x8B\xEC\x83\xC4\xF8", 6) || !had_urlap_epit((HMODULE)base)) { dbglog("sajat hadjaratok: nem alkalmazhato"); return; }
    had_u_gomb = VirtualAlloc(NULL, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE); if (!had_u_gomb) return;
    memcpy(had_u_gomb, g, H->gomb_h); had_u_gomb[H->gomb_h] = 0xE9; *(DWORD *)(had_u_gomb + H->gomb_h + 1) = (DWORD)g + H->gomb_h - (DWORD)(had_u_gomb + H->gomb_h + 5);
    had_u_valaszt = H->valaszt; had_u_szoveg = H->szoveg; had_u_idoszak = H->idoszak;
    patch_slot(base, lr, (void *)h_LoadResource, (void **)&o_LoadResource); patch_slot(base, sr, (void *)h_SizeofResource, (void **)&o_SizeofResource);
    had_hivasok(kod, kn, H->valaszt, (void *)hh_valaszt, 1); had_hivasok(kod, kn, H->szoveg, (void *)hh_szoveg, 1); had_hivasok(kod, kn, H->idoszak, (void *)hh_idoszak, 1);
    if (VirtualProtect(g, 6, PAGE_EXECUTE_READWRITE, &r)) { g[0] = 0xE9; *(DWORD *)(g + 1) = (DWORD)hh_gomb - (DWORD)g - 5; VirtualProtect(g, 6, r, &r); }
    dbglog("sajat hadjaratok: %d", had_db);
}
