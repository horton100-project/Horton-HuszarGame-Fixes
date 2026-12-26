/* A telepito ezzel allitja ossze a sajat hadjaratot a jatekos gyari fajljaibol (hadjarat.dll)
   Copyright (c) 2026 Szilvasi David, MIT License */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "hadjarat.h"

static BYTE *be(const wchar_t *f, DWORD *n)
{
    HANDLE h = CreateFileW(f, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL); BYTE *b = NULL; DWORD l;
    if (h == INVALID_HANDLE_VALUE) return NULL;
    l = GetFileSize(h, NULL);
    if (l < 1 << 20 && (b = calloc(l + 4, 1)) && (!ReadFile(h, b, l, n, NULL) || *n != l)) { free(b); b = NULL; }
    CloseHandle(h); return b;
}
static int ki(const wchar_t *f, const void *b, DWORD n)
{
    HANDLE h; DWORD w = 0; int jo; SetFileAttributesW(f, FILE_ATTRIBUTE_NORMAL);
    h = CreateFileW(f, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL); if (h == INVALID_HANDLE_VALUE) return 0;
    jo = WriteFile(h, b, n, &w, NULL) && w == n; CloseHandle(h); return jo;
}
static DWORD ujjlenyomat(const BYTE *b, DWORD n) { DWORD h = 2166136261u; while (n--) h = (h ^ *b++) * 16777619u; return h; }
#define KAMPANY11 0x4636295Eu                  /* a gyari oszi hadjarat; a kampany15.dat ugyanez */
#define VAROS11   0xE62995F8u
static BYTE *gyari(const wchar_t *m, const wchar_t *nev, DWORD kell, DWORD *n)
{
    static const wchar_t *const v[] = { L"11", L"15" }; wchar_t u[600]; int i; BYTE *b;
    for (i = 0; i < 2; i++) { _snwprintf(u, 599, L"%ls\\Data\\%ls%ls.dat", m, nev, v[i]); u[599] = 0; if ((b = be(u, n))) { if (ujjlenyomat(b, *n) == kell) return b; free(b); } }
    return NULL;
}
/* 0: kesz, 1: a gyari hadjarat hianyzik vagy at van irva, 2: hibas recept, 3: nem irhato */
int WINAPI Telepit(const wchar_t *m, const wchar_t *recept, const wchar_t *ini, int szam)
{
    DWORD n, nv, nr, ni; BYTE *a = gyari(m, L"kampany", KAMPANY11, &n), *v = gyari(m, L"varos", VAROS11, &nv), *r = be(recept, &nr), *i = be(ini, &ni); int h, s, *b = NULL, e = 1; wchar_t u[600];
    /* amit a jatekos a szerkesztoben mar atirt, azt meghagyjuk */
    _snwprintf(u, 599, L"%ls\\Data\\hadjarat%d.ini", m, szam); u[599] = 0;
    if (GetPrivateProfileIntW(L"Hadjarat", L"Atirva", 0, u) == 1) { _snwprintf(u, 599, L"%ls\\Data\\kampany1%d.dat", m, szam); u[599] = 0; if (GetFileAttributesW(u) != INVALID_FILE_ATTRIBUTES) { e = 0; goto vege; } }
    if (a && v) {
        e = 2;
        if (r && i && (b = hadjarat_epit((int *)a, n / 4, (char *)r, szam, &h, &s)) && hadjarat_varosok((int *)v, nv / 4, (char *)r)) {
            e = 3;
            _snwprintf(u, 599, L"%ls\\Data\\kampany1%d.dat", m, szam); u[599] = 0;
            if (ki(u, b, h * 4)) {
                _snwprintf(u, 599, L"%ls\\Data\\varos1%d.dat", m, szam); u[599] = 0;
                if (ki(u, v, nv)) { _snwprintf(u, 599, L"%ls\\Data\\hadjarat%d.ini", m, szam); u[599] = 0; if (ki(u, i, ni)) e = 0; }
            }
        }
    }
vege:
    free(a); free(v); free(r); free(i); free(b); return e;
}
