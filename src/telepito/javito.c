/* A grafikus telepito segedkonyvtara - Copyright (c) 2026 Szilvasi David, MIT License.
   Ugyanazt csinalja, mint a telepites.ps1: megkeresi es felismeri az eredeti jatekot (MD5),
   es javitott masolatot keszit az exe-jebol. Az eredetihez nem nyul.
   A telepito.nsi hivja a System::Call segitsegevel.

   Ha uj jatekverziot veszel fel, a telepites.ps1 $verziok tablajat is bovitsd! */
#include <windows.h>
#include <wincrypt.h>
#include <string.h>

#define JATEKOK 3
#define PUFFER 1024          /* az NSIS szovegpufferenek merete */

/* Ellenoriz() eredmenye */
enum { NINCS_ITT = 0, RENDBEN = 1, MAS_VERZIO = 2, NEM_TESZTELT = 3 };
/* NEM_TESZTELT: ismeretlen kiadas, de minden atirando resz egyertelmuen megtalalhato benne */
/* Javit() eredmenye */
enum { J_OK = 0, J_OLVASAS = 1, J_VERZIO = 2, J_TARTALOM = 3, J_IRAS = 4 };

/* Az eredeti programfajl lehetseges nevei. Az 1848 eredeti magyar kiadasaban SzHarc.exe a neve. */
#define NEVEK 2
static const wchar_t *const g_exe[JATEKOK][NEVEK] = {
    { L"1848.exe", L"SzHarc.exe" }, { L"Libertate.exe", NULL }, { L"Hunyadi.exe", NULL }
};
static const wchar_t *const g_ki[JATEKOK]  = { L"1848_ablakos.exe", L"Libertate_ablakos.exe", L"Hunyadi_ablakos.exe" };

typedef struct {
    int jatek;
    const char *md5;
    const wchar_t *nev;
    DWORD ver, fs[2], sd[2];     /* version.dll, FullScreen es SelectDriver helye; 0 = nincs */
} VERZIO;

static const VERZIO g_verziok[] = {
    { 0, "76D53CBD937EEB57DA6609132FE3E312", L"1848 v1.3 (Matrix Games)", 0x15DD29, { 0x1BD42D, 0 },   { 0x1BD48A, 0 } },
    { 0, "227EE3B760F27E5DBF200DCF65692494", L"1848 v1.3 (magyar)",  0x135D29, { 0x1922E4, 0 },        { 0x192341, 0 } },
    { 1, "AEE4EEDB0E08E8B31C4B34C264DECB67", L"Pro Libertate v1.2",  0x1A9FD5, { 0x249C53, 0x1D150B }, { 0x249CB0, 0 } },
    { 1, "8C8BCA6398DEE6319474FD529251F819", L"Pro Libertate v1.50", 0x1D8FBD, { 0x204BB2, 0x2785BA }, { 0x204C0F, 0x278617 } },
    { 1, "FAD794C867421B6D3806BE3578B47EB5", L"Pro Libertate v1.70", 0x1E2601, { 0x20E9AA, 0x285F3E }, { 0x20EA07, 0x285F9B } },
    { 2, "F3CB29275509BC99814985F8A2A23D14", L"Hunyadi hadai v1.00", 0x2067E9, { 0x236330, 0x2D08F8 }, { 0x23638D, 0x2D0955 } },
};
#define VERZIOK (sizeof g_verziok / sizeof g_verziok[0])
#define PL12 2                   /* a Pro Libertate v1.2 sorszama a tablaban */

/* ------------------------------------------------------------------ segedek */

static BOOL utvonal(wchar_t *ki, const wchar_t *mappa, const wchar_t *nev)
{
    int n = lstrlenW(mappa);
    if (n == 0 || n + lstrlenW(nev) + 2 > MAX_PATH) return FALSE;
    lstrcpyW(ki, mappa);
    if (ki[n - 1] != L'\\') lstrcatW(ki, L"\\");
    lstrcatW(ki, nev);
    return TRUE;
}

static BYTE *beolvas(const wchar_t *fajl, DWORD *meret)
{
    HANDLE h = CreateFileW(fajl, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    BYTE *b = NULL;
    DWORD n, olvasott;
    if (h == INVALID_HANDLE_VALUE) return NULL;
    n = GetFileSize(h, NULL);
    if (n != INVALID_FILE_SIZE && n > 0 && n < 64u * 1024 * 1024) {
        b = HeapAlloc(GetProcessHeap(), 0, n + 64);      /* +64: a 210.txt zarosoranak */
        if (b && (!ReadFile(h, b, n, &olvasott, NULL) || olvasott != n)) {
            HeapFree(GetProcessHeap(), 0, b);
            b = NULL;
        }
    }
    CloseHandle(h);
    *meret = n;
    return b;
}

static BOOL kiir(const wchar_t *fajl, const BYTE *b, DWORD n)
{
    HANDLE h;
    DWORD irt = 0;
    BOOL ok;
    SetFileAttributesW(fajl, FILE_ATTRIBUTE_NORMAL);
    h = CreateFileW(fajl, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return FALSE;
    ok = WriteFile(h, b, n, &irt, NULL) && irt == n;
    if (!CloseHandle(h)) ok = FALSE;
    if (!ok) DeleteFileW(fajl);
    return ok;
}

static BOOL md5(const BYTE *b, DWORD n, char ki[33])
{
    HCRYPTPROV p;
    HCRYPTHASH h;
    BYTE d[16];
    DWORD dn = sizeof d;
    BOOL ok = FALSE;
    int i;
    if (!CryptAcquireContextW(&p, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) return FALSE;
    if (CryptCreateHash(p, CALG_MD5, 0, 0, &h)) {
        ok = CryptHashData(h, b, n, 0) && CryptGetHashParam(h, HP_HASHVAL, d, &dn, 0);
        CryptDestroyHash(h);
    }
    CryptReleaseContext(p, 0);
    if (!ok) return FALSE;
    for (i = 0; i < 16; i++) {
        ki[2 * i]     = "0123456789ABCDEF"[d[i] >> 4];
        ki[2 * i + 1] = "0123456789ABCDEF"[d[i] & 15];
    }
    ki[32] = 0;
    return TRUE;
}

static const VERZIO *felismer(int jatek, const BYTE *b, DWORD n)
{
    char h[33];
    unsigned i;
    if (!md5(b, n, h)) return NULL;
    for (i = 0; i < VERZIOK; i++)
        if (g_verziok[i].jatek == jatek && !strcmp(g_verziok[i].md5, h)) return &g_verziok[i];
    return NULL;
}

/* ------------------------------------------------------------------ ismeretlen kiadas

   Ugyanazokat a javitasokat keresi meg tartalom alapjan, amelyeket az ismert verzioknal a
   tablazat ad meg: a version.dll importjat es a TDXDraw komponensek Options beallitasait
   (Delphi urlap: 07 "Options" 0B, majd hossz + nev elemek, a vegen 0). */

static BOOL csere(BYTE *b, DWORD n, DWORD hely, const void *regi, const void *uj, DWORD hossz);

static BOOL egyezik(const BYTE *b, DWORD n, DWORD i, const char *s, DWORD h)
{
    return i + h <= n && !memcmp(b + i, s, h);
}

static BOOL altalanos_javitas(BYTE *b, DWORD n)
{
    DWORD i, j, pe, ver = 0, verdb = 0, urlap = 0;
    if (n < 0x400 || b[0] != 'M' || b[1] != 'Z') return FALSE;
    pe = *(DWORD *)(b + 0x3C);
    if (pe > n - 0x100 || memcmp(b + pe, "PE\0\0\x4C\x01", 6)) return FALSE;      /* 32 bites exe */
    for (i = 0; i + 13 <= n; i++) {
        if (egyezik(b, n, i, "\0version.dll", 13)) { ver = i + 2; verdb++; }
        if (egyezik(b, n, i, "\7Options\x0B", 9)) {
            DWORD fs = 0, sd = 0, rm = 0;
            for (j = i + 9; j < n && b[j]; j += b[j] + 1) {
                if (egyezik(b, n, j, "\x0C" "doFullScreen", 13)) fs = j + 3;
                if (egyezik(b, n, j, "\x0E" "doSelectDriver", 15)) sd = j + 3;
                if (egyezik(b, n, j, "\x0E" "doRetainedMode", 15)) rm = j + 3;
            }
            if (!fs) continue;
            csere(b, n, fs, "FullScreen", "WaitVBlank", 10);
            if (rm) {
                csere(b, n, rm, "RetainedMode", "SystemMemory", 12);
                if (sd) csere(b, n, sd, "SelectDriver", "DirectX7Mode", 12);
            } else if (sd) {
                csere(b, n, sd, "SelectDriver", "SystemMemory", 12);
            } else {
                return FALSE;
            }
            urlap++;
        }
    }
    if (verdb != 1 || urlap == 0) return FALSE;
    csere(b, n, ver, "ersion", "1848fx", 6);
    b[pe + 0x16] |= 0x20;                                                        /* 4 GB cimter (LAA) */
    return TRUE;
}

static BOOL fajl_letezik(const wchar_t *fajl)
{
    DWORD a = GetFileAttributesW(fajl);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

/* Az eredeti programfajl teljes utvonala a mappaban; FALSE, ha egyik nev sincs meg. */
static BOOL eredeti_exe(wchar_t *ki, int jatek, const wchar_t *mappa)
{
    int i;
    for (i = 0; i < NEVEK && g_exe[jatek][i]; i++)
        if (utvonal(ki, mappa, g_exe[jatek][i]) && fajl_letezik(ki)) return TRUE;
    return FALSE;
}

static BOOL eredeti_nev(int jatek, const wchar_t *nev)
{
    int i;
    for (i = 0; i < NEVEK && g_exe[jatek][i]; i++)
        if (!lstrcmpiW(nev, g_exe[jatek][i])) return TRUE;
    return FALSE;
}

/* ------------------------------------------------------------------ felismeres */

/* Melyik verzio van a mappaban? A nevet a "nev" pufferbe irja (legalabb PUFFER karakter). */
int WINAPI Ellenoriz(int jatek, const wchar_t *mappa, wchar_t *nev)
{
    wchar_t f[MAX_PATH];
    const VERZIO *v;
    BYTE *b;
    DWORD n;
    nev[0] = 0;
    if (jatek < 0 || jatek >= JATEKOK) return NINCS_ITT;
    if (!eredeti_exe(f, jatek, mappa)) return NINCS_ITT;
    b = beolvas(f, &n);
    if (!b) return MAS_VERZIO;
    v = felismer(jatek, b, n);
    if (!v) {
        BOOL javithato = altalanos_javitas(b, n);        /* csak a memoriaban */
        HeapFree(GetProcessHeap(), 0, b);
        return javithato ? NEM_TESZTELT : MAS_VERZIO;
    }
    HeapFree(GetProcessHeap(), 0, b);
    lstrcpyW(nev, v->nev);
    return RENDBEN;
}

/* ------------------------------------------------------------------ kereses */

typedef struct ELEM { struct ELEM *kov; int melyseg; wchar_t ut[MAX_PATH]; } ELEM;
static ELEM *g_elso, *g_utolso;

static void sorba(const wchar_t *ut, int melyseg)
{
    ELEM *e;
    if (lstrlenW(ut) >= MAX_PATH - 1) return;
    e = HeapAlloc(GetProcessHeap(), 0, sizeof *e);
    if (!e) return;
    e->kov = NULL;
    e->melyseg = melyseg;
    lstrcpyW(e->ut, ut);
    if (g_utolso) g_utolso->kov = e; else g_elso = e;
    g_utolso = e;
}

static BOOL kihagyando(const wchar_t *nev)
{
    static const wchar_t *const k[] = { L".", L"..", L"Windows", L"Windows.old", L"WinSxS", L"$Recycle.Bin",
        L"System Volume Information", L"AppData", L"node_modules", L".git", L"WindowsApps", L"Recovery" };
    unsigned i;
    for (i = 0; i < sizeof k / sizeof k[0]; i++)
        if (!lstrcmpiW(nev, k[i])) return TRUE;
    return FALSE;
}

static int rang(int allapot)
{
    return allapot == RENDBEN ? 3 : allapot == NEM_TESZTELT ? 2 : allapot == MAS_VERZIO ? 1 : 0;
}

/* Szelessegi bejaras: a "talalt" tomb kitoltese. Ha tobb peldany van, a tamogatott az elso. */
static void bejar(wchar_t talalt[JATEKOK][MAX_PATH], int max_melyseg, DWORD ido_ms, int csak)
{
    int allapot[JATEKOK] = { 0 };
    DWORD kezdet = GetTickCount();
    wchar_t minta[MAX_PATH], al[MAX_PATH], nev[PUFFER];
    int i;
    while (g_elso) {
        ELEM *e = g_elso;
        BOOL kesz = TRUE;
        for (i = 0; i < JATEKOK; i++)
            if ((csak < 0 || csak == i) && allapot[i] != RENDBEN) kesz = FALSE;
        if (!kesz && GetTickCount() - kezdet < ido_ms && utvonal(minta, e->ut, L"*")) {
            WIN32_FIND_DATAW fd;
            HANDLE h = FindFirstFileW(minta, &fd);
            if (h != INVALID_HANDLE_VALUE) {
                do {
                    if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                        if (e->melyseg < max_melyseg && !(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
                            && !kihagyando(fd.cFileName) && utvonal(al, e->ut, fd.cFileName))
                            sorba(al, e->melyseg + 1);
                    } else {
                        for (i = 0; i < JATEKOK; i++) {
                            int a;
                            if ((csak >= 0 && csak != i) || allapot[i] == RENDBEN) continue;
                            if (!eredeti_nev(i, fd.cFileName)) continue;
                            a = Ellenoriz(i, e->ut, nev);
                            if (rang(a) > rang(allapot[i])) {
                                allapot[i] = a;
                                lstrcpyW(talalt[i], e->ut);
                            }
                        }
                    }
                } while (FindNextFileW(h, &fd));
                FindClose(h);
            }
        }
        g_elso = e->kov;
        if (!g_elso) g_utolso = NULL;
        HeapFree(GetProcessHeap(), 0, e);
    }
}

/* Megkeresi a jatekokat a merevlemezeken; a harom puffer legalabb PUFFER karakteres. */
int WINAPI Keres(wchar_t *m0, wchar_t *m1, wchar_t *m2)
{
    wchar_t talalt[JATEKOK][MAX_PATH] = { { 0 } };
    wchar_t gyoker[] = L"C:\\", matrix[] = L"C:\\Matrix Games";
    DWORD meghajtok = GetLogicalDrives();
    int i;
    for (i = 2; i < 26; i++) {               /* eloszor a jatek alapertelmezett helye */
        matrix[0] = (wchar_t)(L'A' + i);
        gyoker[0] = matrix[0];
        if ((meghajtok >> i & 1) && GetDriveTypeW(gyoker) == DRIVE_FIXED) sorba(matrix, 0);
    }
    for (i = 2; i < 26; i++) {
        gyoker[0] = (wchar_t)(L'A' + i);
        if ((meghajtok >> i & 1) && GetDriveTypeW(gyoker) == DRIVE_FIXED) sorba(gyoker, 0);
    }
    bejar(talalt, 5, 10000, -1);
    lstrcpyW(m0, talalt[0]);
    lstrcpyW(m1, talalt[1]);
    lstrcpyW(m2, talalt[2]);
    return 0;
}

/* A felhasznalo altal valasztott mappaban vagy annak almappaiban keresi a jatekot. */
int WINAPI Pontosit(int jatek, const wchar_t *mappa, wchar_t *ki)
{
    wchar_t talalt[JATEKOK][MAX_PATH] = { { 0 } };
    lstrcpynW(ki, mappa, PUFFER);
    if (jatek < 0 || jatek >= JATEKOK) return 0;
    sorba(mappa, 0);
    bejar(talalt, 3, 5000, jatek);
    if (!talalt[jatek][0]) return 0;
    lstrcpyW(ki, talalt[jatek]);
    return 1;
}

/* ------------------------------------------------------------------ javitas */

static BOOL csere(BYTE *b, DWORD n, DWORD hely, const void *regi, const void *uj, DWORD hossz)
{
    if (hely + hossz > n || memcmp(b + hely, regi, hossz)) return FALSE;
    memcpy(b + hely, uj, hossz);
    return TRUE;
}

int WINAPI Javit(int jatek, const wchar_t *mappa)
{
    wchar_t be[MAX_PATH], ki[MAX_PATH];
    const VERZIO *v;
    BYTE *b;
    DWORD n;
    BOOL ok;
    int i, eredmeny;
    if (jatek < 0 || jatek >= JATEKOK || !eredeti_exe(be, jatek, mappa) || !utvonal(ki, mappa, g_ki[jatek]))
        return J_OLVASAS;
    b = beolvas(be, &n);
    if (!b) return J_OLVASAS;
    v = felismer(jatek, b, n);
    if (!v) {
        eredmeny = !altalanos_javitas(b, n) ? J_VERZIO : kiir(ki, b, n) ? J_OK : J_IRAS;
    } else {
        ok = csere(b, n, 0x116, "\x8E", "\xAE", 1);                          /* 4 GB cimter (LAA) */
        ok = ok && csere(b, n, v->ver, "ersion", "1848fx", 6);               /* version.dll -> v1848fx.dll */
        for (i = 0; i < 2; i++) {
            if (v->fs[i]) ok = ok && csere(b, n, v->fs[i], "FullScreen", "WaitVBlank", 10);    /* ablakos mod */
            if (v->sd[i]) ok = ok && csere(b, n, v->sd[i], "electDriver", "ystemMemory", 11);  /* rendszermemoria */
        }
        if (v == &g_verziok[PL12]) {   /* csatater-urlap: Retained Mode es meghajtovalasztas kikapcsolasa */
            ok = ok && csere(b, n, 0x1D155C, "RetainedMode", "SystemMemory", 12);
            ok = ok && csere(b, n, 0x1D1576, "SelectDriver", "DirectX7Mode", 12);
        }
        eredmeny = !ok ? J_TARTALOM : kiir(ki, b, n) ? J_OK : J_IRAS;
    }
    HeapFree(GetProcessHeap(), 0, b);
    return eredmeny;
}

/* A Pro Libertate v1.70 hivatalos kampanyszerkesztoje (Libertate Editor.exe) - ugyanaz a motor,
   ugyanazok a javitasok. 0: elkeszult, 1: nincs a mappaban vagy mas kiadas, 4: irasi hiba. */
int WINAPI JavitSzerkeszto(const wchar_t *mappa)
{
    static const char MD5[] = "082DC873C09DBC4DB8B8B6FA1CFB1851";
    wchar_t be[MAX_PATH], ki[MAX_PATH];
    char h[33];
    BYTE *b;
    DWORD n;
    BOOL ok;
    int eredmeny;
    if (!utvonal(be, mappa, L"Libertate Editor.exe") || !utvonal(ki, mappa, L"Kampanyszerkeszto_ablakos.exe")) return 1;
    b = beolvas(be, &n);
    if (!b) return 1;
    ok = md5(b, n, h) && !strcmp(h, MD5);
    ok = ok && csere(b, n, 0x116, "\x8E", "\xAE", 1);
    ok = ok && csere(b, n, 0x1CEA59, "ersion", "1848fx", 6);
    ok = ok && csere(b, n, 0x1FB45E, "FullScreen", "WaitVBlank", 10) && csere(b, n, 0x2729F2, "FullScreen", "WaitVBlank", 10);
    ok = ok && csere(b, n, 0x1FB4BB, "electDriver", "ystemMemory", 11) && csere(b, n, 0x272A4F, "electDriver", "ystemMemory", 11);
    eredmeny = !ok ? 1 : kiir(ki, b, n) ? 0 : 4;
    HeapFree(GetProcessHeap(), 0, b);
    return eredmeny;
}

/* Az eredeti programfajl teljes utvonala (a parancsikon ikonjahoz); ki: legalabb PUFFER karakter. */
int WINAPI EredetiExe(int jatek, const wchar_t *mappa, wchar_t *ki)
{
    ki[0] = 0;
    return jatek >= 0 && jatek < JATEKOK && eredeti_exe(ki, jatek, mappa);
}

/* 1, ha a mappaban az 1848 nemzetkozi (Matrix Games) kiadasa van: csak ehhez kell magyaritas
   es nyelvvalaszto indito. Az eredeti, sulinetes kiadas eleve magyar nyelvu. */
int WINAPI Nemzetkozi(const wchar_t *mappa)
{
    static const char jel[] = "Data\\tutorial2.txt";      /* a magyar kiadasban: Data\tutorial.txt */
    wchar_t f[MAX_PATH];
    BYTE *b;
    DWORD n, i;
    int van = 0;
    if (!eredeti_exe(f, 0, mappa)) return 0;
    b = beolvas(f, &n);
    if (!b) return 0;
    for (i = 0; !van && i + sizeof jel <= n; i++) van = !memcmp(b + i, jel, sizeof jel);
    HeapFree(GetProcessHeap(), 0, b);
    return van;
}

/* 210.txt: a Huszar Games eredeti magyar bevezetoje (Data\220.txt), a felhasznalo SAJAT
   peldanyabol keszul, mert ezt a szoveget engedely nelkul nem tesszuk kozze. */
int WINAPI Bevezeto(const wchar_t *mappa)
{
    static const char zaro[] = "\r\n1848. december - 1849. febru\xE1r";      /* windows-1250 */
    wchar_t be[MAX_PATH], ki[MAX_PATH];
    BYTE *b;
    DWORD n, i;
    BOOL ok;
    if (!utvonal(be, mappa, L"Data\\220.txt") || !utvonal(ki, mappa, L"Nyelv\\hu\\Data\\210.txt")) return 0;
    b = beolvas(be, &n);
    if (!b) return 0;
    for (i = 0; i < n; i++) {
        switch (b[i]) {
        case 0xF5: b[i] = 0xF6; break;
        case 0xFB: b[i] = 0xFC; break;
        case 0xD5: b[i] = 0xD6; break;
        case 0xDB: b[i] = 0xDC; break;
        }
    }
    while (n > 0 && (b[n-1] == ' ' || b[n-1] == '\r' || b[n-1] == '\n' || b[n-1] == '\t')) n--;
    memcpy(b + n, zaro, sizeof zaro - 1);
    ok = kiir(ki, b, n + sizeof zaro - 1);
    HeapFree(GetProcessHeap(), 0, b);
    return ok;
}
