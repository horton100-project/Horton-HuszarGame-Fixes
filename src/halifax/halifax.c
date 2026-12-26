/* Pro Libertate Halifax-javitas - segedkonyvtar a telepitohoz.
   Copyright (c) 2026 Szilvasi David, MIT License. libjpeg-turbo: IJG/BSD licenc.
   A jatek kepeit nem tartalmazza: a jatekos sajat DXG\palya3x.jpg fajljaiba, veszteseg nelkul
   (JPEG-egyutthatok szintjen) irja be a part rajzat, es a Data\Terep3.dat egy mezojet teszi partta. */
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
#include "jpeglib.h"
#include "jerror.h"
#include "folt.h"

#define PUFFER 1024
#define DB 4
enum { NINCS = 0, EREDETI = 1, JAVITOTT = 2, MAS = 3, FELIG = 4 };       /* Allapot() */
enum { OK_ = 0, H_OLVAS = 1, H_MAS = 2, H_KEP = 3, H_IRAS = 4, H_ELLEN = 5 }; /* Telepit() */
#include "md5uj.h"           /* a kesz fajlok MD5-je */

static const struct { const wchar_t *ut, *nev; const char *regi; const short *folt; } F[DB] = {
    { L"DXG\\palya30.jpg",  L"palya30.jpg", "B0D847F1A01B691CAFEC16DDFCABFF74", folt0 },
    { L"DXG\\palya31.jpg",  L"palya31.jpg", "04D102073F16BFC8A4115A387CA655AF", folt1 },
    { L"DXG\\palya32.jpg",  L"palya32.jpg", "3E9425F153FC237C7E6474025F2DB038", folt2 },
    { L"Data\\Terep3.dat",  L"Terep3.dat",  "9A25DD672687D1A7D37A0387733FEF41", NULL },
};
#define MENTES L"Halifax-mentes"

static BOOL ut(wchar_t *ki, const wchar_t *m, const wchar_t *n)
{
    int h = lstrlenW(m);
    if (!h || h + lstrlenW(n) + 2 > MAX_PATH) return FALSE;
    lstrcpyW(ki, m);
    if (ki[h - 1] != L'\\') lstrcatW(ki, L"\\");
    lstrcatW(ki, n);
    return TRUE;
}
static BYTE *be(const wchar_t *f, DWORD *n)
{
    HANDLE h = CreateFileW(f, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    BYTE *b = NULL; DWORD k;
    if (h == INVALID_HANDLE_VALUE) return NULL;
    *n = GetFileSize(h, NULL);
    if (*n != INVALID_FILE_SIZE && *n > 0 && *n < 64u << 20 && (b = HeapAlloc(GetProcessHeap(), 0, *n)) != NULL)
        if (!ReadFile(h, b, *n, &k, NULL) || k != *n) { HeapFree(GetProcessHeap(), 0, b); b = NULL; }
    CloseHandle(h);
    return b;
}
static BOOL md5(const BYTE *b, DWORD n, char ki[33])
{
    HCRYPTPROV p; HCRYPTHASH h; BYTE d[16]; DWORD dn = 16; BOOL ok = FALSE; int i;
    if (!CryptAcquireContextW(&p, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) return FALSE;
    if (CryptCreateHash(p, CALG_MD5, 0, 0, &h)) {
        ok = CryptHashData(h, b, n, 0) && CryptGetHashParam(h, HP_HASHVAL, d, &dn, 0);
        CryptDestroyHash(h);
    }
    CryptReleaseContext(p, 0);
    for (i = 0; ok && i < 16; i++) wsprintfA(ki + 2 * i, "%02X", d[i]);
    return ok;
}
static int allapot1(const wchar_t *f, int i)
{
    DWORD n; char h[33] = ""; int a = MAS;
    BYTE *b = be(f, &n);
    if (!b) return NINCS;
    if (md5(b, n, h)) a = !strcmp(h, F[i].regi) ? EREDETI : !strcmp(h, UJ[i]) ? JAVITOTT : MAS;
    HeapFree(GetProcessHeap(), 0, b);
    return a;
}
/* Elobb ideiglenes fajlba ir, csak utana cserel, igy felbeszakadva sem marad felkesz fajl. */
static BOOL ki(const wchar_t *f, const BYTE *b, DWORD n)
{
    wchar_t t[MAX_PATH]; HANDLE h; DWORD k = 0; BOOL ok;
    if (lstrlenW(f) + 5 > MAX_PATH) return FALSE;
    lstrcpyW(t, f); lstrcatW(t, L".uj");
    h = CreateFileW(t, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return FALSE;
    ok = WriteFile(h, b, n, &k, NULL) && k == n;
    if (!CloseHandle(h)) ok = FALSE;
    if (ok) { SetFileAttributesW(f, FILE_ATTRIBUTE_NORMAL); ok = MoveFileExW(t, f, MOVEFILE_REPLACE_EXISTING); }
    if (!ok) DeleteFileW(t);
    return ok;
}

struct hiba { struct jpeg_error_mgr p; jmp_buf j; };
static void kilep(j_common_ptr c) { longjmp(((struct hiba *)c->err)->j, 1); }
static void csend(j_common_ptr c) { (void)c; }

static BOOL kep(const BYTE *b, DWORD n, const short *f, unsigned char **uj, unsigned long *un)
{
    struct jpeg_decompress_struct a; struct jpeg_compress_struct c; struct hiba e;
    jvirt_barray_ptr *p; int k, i;
    a.err = c.err = jpeg_std_error(&e.p);
    e.p.error_exit = kilep; e.p.output_message = csend;
    *uj = NULL; *un = 0;
    jpeg_create_decompress(&a); jpeg_create_compress(&c);
    if (setjmp(e.j)) { jpeg_destroy_compress(&c); jpeg_destroy_decompress(&a); return FALSE; }
    jpeg_mem_src(&a, b, n);
    jpeg_read_header(&a, TRUE);
    p = jpeg_read_coefficients(&a);
    for (k = 0; f[k] >= 0; ) {
        JBLOCKARRAY s = a.mem->access_virt_barray((j_common_ptr)&a, p[f[k]], f[k + 1], 1, TRUE);
        JCOEF *q = s[0][f[k + 2]]; int m = f[k + 3];
        for (k += 4, i = 0; i < m; i++, k += 2) q[f[k]] = (JCOEF)(q[f[k]] + f[k + 1]);
    }
    jpeg_copy_critical_parameters(&a, &c);
    jpeg_mem_dest(&c, uj, un);
    jpeg_write_coefficients(&c, p);
    jpeg_finish_compress(&c); jpeg_destroy_compress(&c);
    jpeg_finish_decompress(&a); jpeg_destroy_decompress(&a);
    return TRUE;
}

/* A mappaban levo Pro Libertate allapota */
int WINAPI Allapot(const wchar_t *m)
{
    wchar_t f[MAX_PATH]; int i, a, e = 0, j = 0;
    if (!ut(f, m, L"Libertate.exe") || GetFileAttributesW(f) == INVALID_FILE_ATTRIBUTES) return NINCS;
    for (i = 0; i < DB; i++) {
        if (!ut(f, m, F[i].ut)) return NINCS;
        a = allapot1(f, i);
        if (a == NINCS) return NINCS;
        if (a == MAS) return MAS;
        if (a == EREDETI) e++; else j++;
    }
    return !j ? EREDETI : !e ? JAVITOTT : FELIG;
}

int WINAPI Telepit(const wchar_t *m)
{
    wchar_t f[MAX_PATH], d[MAX_PATH], g[MAX_PATH]; int i, r = Allapot(m);
    BYTE *kesz[DB] = { 0 }; DWORD kn[DB] = { 0 }; unsigned char *jp[DB] = { 0 };
    if (r == JAVITOTT) return OK_;
    if (r == MAS) return H_MAS;
    if (r == NINCS) return H_OLVAS;
    r = OK_;
    /* 1. minden a memoriaban keszul el, es ellenorzes utan kerul csak lemezre */
    for (i = 0; i < DB && !r; i++) {
        DWORD n; BYTE *b; char h[33] = "";
        ut(f, m, F[i].ut);
        if (allapot1(f, i) == JAVITOTT) continue;
        if (!(b = be(f, &n))) { r = H_OLVAS; break; }
        if (F[i].folt) {
            unsigned long un;
            if (!kep(b, n, F[i].folt, &jp[i], &un)) r = H_KEP; else { kesz[i] = jp[i]; kn[i] = un; }
            HeapFree(GetProcessHeap(), 0, b);
        } else {
            unsigned k, s = 0;
            b[92] = 100;                                 /* 45;1 mezo: 5 (tenger) -> 100 (part) */
            for (k = 0; k + 1 < n; k++) s += b[k];
            b[n - 1] = (BYTE)(s % 200);                  /* a jatek ellenorzo osszege */
            kesz[i] = b; kn[i] = n;
        }
        if (!r && (!md5(kesz[i], kn[i], h) || strcmp(h, UJ[i]))) r = H_ELLEN;
    }
    /* 2. masolat az eredetikrol */
    if (!r && ut(d, m, MENTES)) {
        CreateDirectoryW(d, NULL);
        for (i = 0; i < DB && !r; i++) {
            if (!kesz[i]) continue;
            ut(f, m, F[i].ut); ut(g, d, F[i].nev);
            if (allapot1(g, i) != EREDETI && (!CopyFileW(f, g, FALSE) || allapot1(g, i) != EREDETI)) r = H_IRAS;
        }
    }
    /* 3. csere */
    for (i = 0; i < DB && !r; i++)
        if (kesz[i]) { ut(f, m, F[i].ut); if (!ki(f, kesz[i], kn[i])) r = H_IRAS; }
    for (i = 0; i < DB; i++) if (jp[i]) free(jp[i]); else if (kesz[i]) HeapFree(GetProcessHeap(), 0, kesz[i]);
    return r;
}

/* Visszaallitas; csak azt irja felul, amit ez a javitas keszitett. 0 = minden az eredeti,
   1 = nem irhato (fut a jatek), 2 = nincs meg a mentett eredeti, ilyenkor a javitott terkep marad */
int WINAPI Visszaallit(const wchar_t *m)
{
    wchar_t f[MAX_PATH], d[MAX_PATH], g[MAX_PATH]; int i, r = 0;
    if (!ut(d, m, MENTES)) return 1;
    for (i = 0; i < DB; i++) {
        BYTE *b; DWORD n;
        ut(f, m, F[i].ut); ut(g, d, F[i].nev);
        if (allapot1(f, i) != JAVITOTT) continue;
        if (allapot1(g, i) != EREDETI || !(b = be(g, &n))) { if (!r) r = 2; continue; }
        if (!ki(f, b, n)) r = 1;
        HeapFree(GetProcessHeap(), 0, b);
    }
    if (!r) { for (i = 0; i < DB; i++) { ut(g, d, F[i].nev); DeleteFileW(g); } RemoveDirectoryW(d); }
    return r;
}

/* ---- kereses: Libertate.exe a merevlemezeken, szelessegi bejaras */
typedef struct E { struct E *k; int m; wchar_t u[MAX_PATH]; } E;
static E *elso, *veg;
static void sor(const wchar_t *u, int m)
{
    E *e = HeapAlloc(GetProcessHeap(), 0, sizeof *e);
    if (!e) return;
    e->k = NULL; e->m = m; lstrcpynW(e->u, u, MAX_PATH);
    if (veg) veg->k = e; else elso = e;
    veg = e;
}
static int rang(int a) { return a == EREDETI ? 4 : a == FELIG ? 3 : a == JAVITOTT ? 2 : a == MAS ? 1 : 0; }
static int bejar(wchar_t *kim, int mely, DWORD ido)
{
    static const wchar_t *const ki_[] = { L".", L"..", L"Windows", L"Windows.old", L"$Recycle.Bin", L"System Volume Information",
        L"AppData", L"WindowsApps", L"Recovery", L"node_modules", L".git", MENTES };
    int legj = 0; DWORD t = GetTickCount(); wchar_t x[MAX_PATH]; unsigned i;
    while (elso) {
        E *e = elso; WIN32_FIND_DATAW d; HANDLE h;
        if (legj < 4 && GetTickCount() - t < ido) {
            int a = Allapot(e->u);
            if (rang(a) > legj) { legj = rang(a); lstrcpyW(kim, e->u); }
            if (e->m < mely && ut(x, e->u, L"*") && (h = FindFirstFileW(x, &d)) != INVALID_HANDLE_VALUE) {
                do {
                    if (!(d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || (d.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) continue;
                    for (i = 0; i < sizeof ki_ / sizeof *ki_ && lstrcmpiW(ki_[i], d.cFileName); i++) ;
                    if (i == sizeof ki_ / sizeof *ki_ && ut(x, e->u, d.cFileName)) sor(x, e->m + 1);
                } while (FindNextFileW(h, &d));
                FindClose(h);
            }
        }
        elso = e->k; if (!elso) veg = NULL;
        HeapFree(GetProcessHeap(), 0, e);
    }
    return legj;
}
int WINAPI Keres(wchar_t *kim)
{
    wchar_t g[] = L"C:\\"; DWORD l = GetLogicalDrives(); int i;
    kim[0] = 0;
    for (i = 2; i < 26; i++) { g[0] = (wchar_t)(L'A' + i); if ((l >> i & 1) && GetDriveTypeW(g) == DRIVE_FIXED) sor(g, 0); }
    return bejar(kim, 5, 10000);
}
int WINAPI Pontosit(const wchar_t *m, wchar_t *kim)
{
    wchar_t t[MAX_PATH] = L"";
    lstrcpynW(kim, m, PUFFER);
    sor(m, 0);
    if (bejar(t, 3, 5000)) lstrcpyW(kim, t);
    return 0;
}
