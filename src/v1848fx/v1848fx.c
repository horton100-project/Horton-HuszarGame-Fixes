/*
 * v1848fx.dll - Windows 10/11 compatibility fix for the games "1848", "Pro Libertate" and "Hunyadi hadai"
 * (Hussar Games, 2005-2008). 1848: Matrix Games / Battlefront freeware edition v1.3 and the original
 * Hungarian edition v1.3;
 * Pro Libertate v1.2, v1.50 and v1.70; Hunyadi hadai v1.00.
 *
 * Loaded by the patched executables (1848_ablakos.exe, Libertate_ablakos.exe) in place of
 * version.dll; the game is recognised by its image size; for unknown editions the needed
 * addresses are looked up at run time.
 *  - forwards the version.dll API to the system DLL
 *  - shows only the primary monitor to the game (multi-monitor fix)
 *  - stretches the game window to the full primary monitor and adjusts the
 *    game's internal resolution values accordingly
 *  - fixes colour-key transparency of 16-bit sprites on 32-bit surfaces
 *  - optionally lets the player recruit into an existing army in Pro Libertate (toborzas.h)
 *  - replaces the few English strings left in the exe with Hungarian
 *    when the English gettext catalogue (locale\en) is not present
 *
 * Copyright (c) 2026 Szilvasi David. MIT License (see LICENSE).
 * This file contains no code or data of the original game.
 */
/* 1848 ablakjavito: version.dll proxy.
   - Az eredeti version.dll fuggvenyeit tovabbadja a rendszer DLL-nek.
   - A jatek szamara a "kepernyot" 1024x768-nak mutatja a fo monitor bal felso
     sarkaban, igy minden ablak (kozepre igazitott, teljes meretu) oda kerul,
     es nem csuszik szet tobb monitor kozott. */
#define COBJMACROS
#include <windows.h>
#include <ddraw.h>
#include <stdlib.h>
#include <stdarg.h>

#define VW 1024
#define VH 768

static HMODULE real;
void *p_GetFileVersionInfoA;
void *p_GetFileVersionInfoByHandle;
void *p_GetFileVersionInfoExA;
void *p_GetFileVersionInfoExW;
void *p_GetFileVersionInfoSizeA;
void *p_GetFileVersionInfoSizeExA;
void *p_GetFileVersionInfoSizeExW;
void *p_GetFileVersionInfoSizeW;
void *p_GetFileVersionInfoW;
void *p_VerFindFileA;
void *p_VerFindFileW;
void *p_VerInstallFileA;
void *p_VerInstallFileW;
void *p_VerLanguageNameA;
void *p_VerLanguageNameW;
void *p_VerQueryValueA;
void *p_VerQueryValueW;
__attribute__((naked)) void s_GetFileVersionInfoA(void) { __asm__ volatile ("jmp *_p_GetFileVersionInfoA"); }
__attribute__((naked)) void s_GetFileVersionInfoByHandle(void) { __asm__ volatile ("jmp *_p_GetFileVersionInfoByHandle"); }
__attribute__((naked)) void s_GetFileVersionInfoExA(void) { __asm__ volatile ("jmp *_p_GetFileVersionInfoExA"); }
__attribute__((naked)) void s_GetFileVersionInfoExW(void) { __asm__ volatile ("jmp *_p_GetFileVersionInfoExW"); }
__attribute__((naked)) void s_GetFileVersionInfoSizeA(void) { __asm__ volatile ("jmp *_p_GetFileVersionInfoSizeA"); }
__attribute__((naked)) void s_GetFileVersionInfoSizeExA(void) { __asm__ volatile ("jmp *_p_GetFileVersionInfoSizeExA"); }
__attribute__((naked)) void s_GetFileVersionInfoSizeExW(void) { __asm__ volatile ("jmp *_p_GetFileVersionInfoSizeExW"); }
__attribute__((naked)) void s_GetFileVersionInfoSizeW(void) { __asm__ volatile ("jmp *_p_GetFileVersionInfoSizeW"); }
__attribute__((naked)) void s_GetFileVersionInfoW(void) { __asm__ volatile ("jmp *_p_GetFileVersionInfoW"); }
__attribute__((naked)) void s_VerFindFileA(void) { __asm__ volatile ("jmp *_p_VerFindFileA"); }
__attribute__((naked)) void s_VerFindFileW(void) { __asm__ volatile ("jmp *_p_VerFindFileW"); }
__attribute__((naked)) void s_VerInstallFileA(void) { __asm__ volatile ("jmp *_p_VerInstallFileA"); }
__attribute__((naked)) void s_VerInstallFileW(void) { __asm__ volatile ("jmp *_p_VerInstallFileW"); }
__attribute__((naked)) void s_VerLanguageNameA(void) { __asm__ volatile ("jmp *_p_VerLanguageNameA"); }
__attribute__((naked)) void s_VerLanguageNameW(void) { __asm__ volatile ("jmp *_p_VerLanguageNameW"); }
__attribute__((naked)) void s_VerQueryValueA(void) { __asm__ volatile ("jmp *_p_VerQueryValueA"); }
__attribute__((naked)) void s_VerQueryValueW(void) { __asm__ volatile ("jmp *_p_VerQueryValueW"); }
static int (WINAPI *o_GetSystemMetrics)(int);
static BOOL (WINAPI *o_SystemParametersInfoA)(UINT, UINT, PVOID, UINT);

static void load_real(void)
{
    char path[MAX_PATH];
    (void)path;
    real = LoadLibraryA("version.dll");
    if (!real) return;
    p_GetFileVersionInfoA = (void *)GetProcAddress(real, "GetFileVersionInfoA");
    p_GetFileVersionInfoByHandle = (void *)GetProcAddress(real, "GetFileVersionInfoByHandle");
    p_GetFileVersionInfoExA = (void *)GetProcAddress(real, "GetFileVersionInfoExA");
    p_GetFileVersionInfoExW = (void *)GetProcAddress(real, "GetFileVersionInfoExW");
    p_GetFileVersionInfoSizeA = (void *)GetProcAddress(real, "GetFileVersionInfoSizeA");
    p_GetFileVersionInfoSizeExA = (void *)GetProcAddress(real, "GetFileVersionInfoSizeExA");
    p_GetFileVersionInfoSizeExW = (void *)GetProcAddress(real, "GetFileVersionInfoSizeExW");
    p_GetFileVersionInfoSizeW = (void *)GetProcAddress(real, "GetFileVersionInfoSizeW");
    p_GetFileVersionInfoW = (void *)GetProcAddress(real, "GetFileVersionInfoW");
    p_VerFindFileA = (void *)GetProcAddress(real, "VerFindFileA");
    p_VerFindFileW = (void *)GetProcAddress(real, "VerFindFileW");
    p_VerInstallFileA = (void *)GetProcAddress(real, "VerInstallFileA");
    p_VerInstallFileW = (void *)GetProcAddress(real, "VerInstallFileW");
    p_VerLanguageNameA = (void *)GetProcAddress(real, "VerLanguageNameA");
    p_VerLanguageNameW = (void *)GetProcAddress(real, "VerLanguageNameW");
    p_VerQueryValueA = (void *)GetProcAddress(real, "VerQueryValueA");
    p_VerQueryValueW = (void *)GetProcAddress(real, "VerQueryValueW");
}

/* A "teljes asztal" (minden monitor egyutt) helyett csak a fo monitort mutatjuk,
   igy az asztal kozepere igazitott ablakok sem csusznak a monitorok koze. */
static int WINAPI h_GetSystemMetrics(int i)
{
    switch (i) {
    case SM_XVIRTUALSCREEN: case SM_YVIRTUALSCREEN: return 0;
    case SM_CXVIRTUALSCREEN: return o_GetSystemMetrics(SM_CXSCREEN);
    case SM_CYVIRTUALSCREEN: return o_GetSystemMetrics(SM_CYSCREEN);
    case SM_CMONITORS: return 1;
    }
    return o_GetSystemMetrics(i);
}

/* Az 1848.exe (v1.3, Matrix kiadas) user32 importjainak helye (RVA) */

static void patch_slot(BYTE *base, DWORD rva, void *nw, void **orig)
{
    void **slot = (void **)(base + rva);
    DWORD old;
    if (!rva) return;
    if (!VirtualProtect(slot, sizeof(void *), PAGE_READWRITE, &old)) return;
    *orig = *slot;
    *slot = nw;
    VirtualProtect(slot, sizeof(void *), old, &old);
}

/* ---- Tamogatott jatekok: a cimek jatekonkent kulonboznek ---- */
/* Felbontasfuggo konstans a kodban: a 4 bajtos ertek az utasitas elejetol 'off'
   bajtra van, az utasitas elso bajtja 'op' (ellenorzes). kind: 'W' szelesseg, 'H' magassag. */
typedef struct { DWORD va; BYTE op, off; char kind; } imm_patch;
#define IW(va) { va, 0xBA, 1, 'W' }    /* mov edx, imm32        */
#define IH(va) { va, 0xBA, 1, 'H' }
#define MH(va) { va, 0xC7, 2, 'H' }    /* mov dword [eax], imm32 */

typedef struct {
    DWORD size_of_image;
    DWORD gsm, swp, cwe, gpa1, gpa2, lsa1, lsa2, lsw;   /* IAT-helyek (RVA) */
    int hu_strings;                                     /* Matrix-kiadas angol maradvanyai */
    imm_patch imm[20];                                  /* felbontas-konstansok (VA), 0-val zarva */
} game_cfg;

static const game_cfg games[] = {
    /* 1848 v1.3 (Matrix Games / Battlefront ingyenes kiadas): terkep-nezet */
    { 0x3DB000, 0x2f268c, 0x2f2574, 0x2f252c, 0x2f21e8, 0x2f2360, 0x2f2250, 0x2f2620, 0x2f261c, 1,
      { IW(0x54318d), MH(0x5431a8), IW(0x5431b9), MH(0x5431d4) } },
    /* 1848 v1.3 (eredeti magyar kiadas, 1848install13.exe): terkep-nezet */
    { 0x3C3000, 0x2ca68c, 0x2ca574, 0x2ca52c, 0x2ca1e8, 0x2ca360, 0x2ca250, 0x2ca620, 0x2ca61c, 0,
      { IW(0x51dbd4), MH(0x51dbea), IW(0x51dbf8), MH(0x51dc0e) } },
    /* Pro Libertate v1.2: terkep-nezet + csatater-ablak */
    { 0x5EE000, 0x41c6b0, 0x41c598, 0x41c554, 0x41c200, 0x41c384, 0x41c26c, 0x41c644, 0x41c640, 0,
      { IW(0x590d0f), MH(0x590d2a), IW(0x590d38), MH(0x590d53),
        IW(0x54fbce), IH(0x54fbdd), IW(0x54fc1c), IH(0x54fc2b) } },
    /* Pro Libertate v1.50: terkep-nezet + csatater-ablak + foablak */
    { 0x63A000, 0x46169c, 0x461584, 0x461540, 0x4611ec, 0x461370, 0x461258, 0x461630, 0x46162c, 0,
      { IW(0x5bbf6f), MH(0x5bbf8a), IW(0x5bbf9b), MH(0x5bbfb6),
        IW(0x5a8002), IH(0x5a8011), IW(0x5a8055), IH(0x5a8064),
        IW(0x5bb739), IH(0x5bb748), IW(0x5bb786), IH(0x5bb795) } },
    /* Pro Libertate v1.70 (hivatalos javitocsomag) */
    { 0x668000, 0x4886b8, 0x4885a0, 0x48855c, 0x488200, 0x48838c, 0x48826c, 0x48864c, 0x488648, 0,
      { IW(0x5c3ad7), MH(0x5c3af2), IW(0x5c3b03), MH(0x5c3b1e),
        IW(0x5aed1e), IH(0x5aed2d), IW(0x5aed71), IH(0x5aed80),
        IW(0x5c32a1), IH(0x5c32b0), IW(0x5c32ee), IH(0x5c32fd) } },
    /* Pro Libertate v1.70 hivatalos kampanyszerkesztoje (Libertate Editor.exe) */
    { 0x64D000, 0x46a6f8, 0x46a5d0, 0x46a584, 0x46a214, 0x46a3a0, 0x46a280, 0x46a684, 0x46a680, 0,
      { IW(0x5b02fb), MH(0x5b0316), IW(0x5b0327), MH(0x5b0342),
        IW(0x59b352), IH(0x59b361), IW(0x59b3a5), IH(0x59b3b4),
        IW(0x5afac5), IH(0x5afad4), IW(0x5afb12), IH(0x5afb21) } },
    /* Hunyadi hadai v1.00: a terkep-nezetet a DXDraw.Display meretebol szamolja,
       ezert itt a Display-t es az ablakmereteket allitjuk (1024x768, 1280x1024, 1280x800) */
    { 0x65D000, 0x43f6c0, 0x43f5a8, 0x43f564, 0x43f200, 0x43f388, 0x43f26c, 0x43f654, 0x43f650, 0,
      { IW(0x5d05bd), IH(0x5d05cc), IW(0x5d0610), IH(0x5d061f), IW(0x5d0663), IH(0x5d0672),
        IW(0x5e3304), IH(0x5e3313), IW(0x5e3351), IH(0x5e3360), IW(0x5e339e), IH(0x5e33ad),
        IW(0x5e3880), IH(0x5e389b), IW(0x5e38e5), IH(0x5e3900), IW(0x5e394a), IH(0x5e3965) } },
};
static const game_cfg *G;

/* A Delphi 7 MultiMon egysege GetProcAddress-szel keri le a GetSystemMetrics-et */
/* ---- Atlatszosag javitas ----
   A 16 bites (555) sprite-ok 32 bites feluletre toltve kicsit mas szint kapnak,
   mint az atlatszo szin (pl. 255 helyett 248), ezert a hatteruk kek maradt.
   SetColorKey-nel a kulcsszinhez nagyon kozeli pixeleket pontosan a kulcsra allitjuk. */
#define MAXVT 8
#ifdef V1848FX_LOG
static int log_n;
static void dbglog(const char *fmt, ...)
{
    char buf[512], path[MAX_PATH], *p;
    va_list ap;
    HANDLE f;
    DWORD w;
    if (log_n++ > 3000) return;
    va_start(ap, fmt);
    wvsprintfA(buf, fmt, ap);
    va_end(ap);
    lstrcatA(buf, "\r\n");
    GetModuleFileNameA(NULL, path, MAX_PATH);
    p = path + lstrlenA(path);
    while (p > path && p[-1] != '\\') p--;
    lstrcpyA(p, "v1848fx.log");
    f = CreateFileA(path, FILE_APPEND_DATA, FILE_SHARE_READ, NULL, OPEN_ALWAYS, 0, NULL);
    if (f != INVALID_HANDLE_VALUE) { WriteFile(f, buf, lstrlenA(buf), &w, NULL); CloseHandle(f); }
}
#else
#define dbglog(...) ((void)0)
#endif
/* vtable-hook tabla: (vtable, index) -> eredeti fuggveny */
#define MAXHOOK 64
static void **hk_vt[MAXHOOK];
static int hk_idx[MAXHOOK];
static void *hk_orig[MAXHOOK];
static int hk_n;
static void *cs_tab[8], *cs_orig[8];
static int cs_n;
static HRESULT (WINAPI *o_DirectDrawCreateEx)(GUID *, LPVOID *, REFIID, IUnknown *);

static void *orig_of(void *obj, int idx)
{
    void **vt = *(void ***)obj;
    int i;
    for (i = 0; i < hk_n; i++) if (hk_vt[i] == vt && hk_idx[i] == idx) return hk_orig[i];
    return NULL;
}

static void hook_slot(void *obj, int idx, void *nw)
{
    void **vt = *(void ***)obj;
    DWORD old;
    if (orig_of(obj, idx) || hk_n >= MAXHOOK || vt[idx] == nw) return;
    if (!VirtualProtect(&vt[idx], sizeof(void *), PAGE_READWRITE, &old)) return;
    hk_vt[hk_n] = vt; hk_idx[hk_n] = idx; hk_orig[hk_n] = vt[idx]; hk_n++;
    vt[idx] = nw;
    VirtualProtect(&vt[idx], sizeof(void *), old, &old);
}

/* "mar javitott" feluletek halmaza (a felulet IUnknown identitasa szerint) */
#define FIXSET 4096
static void *fixed_set[FIXSET];
static int in_fix;

static void *identity(IUnknown *u)
{
    IUnknown *id = NULL;
    if (FAILED(IUnknown_QueryInterface(u, &IID_IUnknown, (void **)&id)) || !id) return u;
    IUnknown_Release(id);
    return id;
}
static unsigned slot_of(void *p) { return ((DWORD_PTR)p >> 4) * 2654435761u % FIXSET; }
static int is_fixed(void *id)
{
    unsigned i = slot_of(id), n;
    for (n = 0; n < FIXSET && fixed_set[i]; n++, i = (i + 1) % FIXSET) if (fixed_set[i] == id) return 1;
    return 0;
}
static void set_fixed(void *id, int on)
{
    unsigned i = slot_of(id), n;
    for (n = 0; n < FIXSET && fixed_set[i]; n++, i = (i + 1) % FIXSET)
        if (fixed_set[i] == id) { if (!on) fixed_set[i] = (void *)1; return; }  /* 1 = torolt hely */
    if (on) {
        i = slot_of(id);
        for (n = 0; n < FIXSET; n++, i = (i + 1) % FIXSET)
            if (!fixed_set[i] || fixed_set[i] == (void *)1) { fixed_set[i] = id; return; }
        ZeroMemory(fixed_set, sizeof fixed_set);   /* tele: ujrakezdjuk */
    }
}

static void fix_pixels(IUnknown *surf, DWORD key)
{
    IDirectDrawSurface7 *s7 = NULL;
    DDSURFACEDESC2 sd;
    DWORD x, y;
    int kr = (key >> 16) & 255, kg = (key >> 8) & 255, kb = key & 255;
    if (FAILED(IUnknown_QueryInterface(surf, &IID_IDirectDrawSurface7, (void **)&s7)) || !s7) return;
    in_fix++;
    ZeroMemory(&sd, sizeof sd);
    sd.dwSize = sizeof sd;
    if (SUCCEEDED(IDirectDrawSurface7_Lock(s7, NULL, &sd, DDLOCK_WAIT, NULL))) {
        if (sd.ddpfPixelFormat.dwRGBBitCount == 32 && sd.lpSurface) {
            for (y = 0; y < sd.dwHeight; y++) {
                DWORD *row = (DWORD *)((BYTE *)sd.lpSurface + y * sd.lPitch);
                for (x = 0; x < sd.dwWidth; x++) {
                    DWORD p = row[x];
                    int r = (p >> 16) & 255, g = (p >> 8) & 255, b = p & 255;
                    if ((p & 0xFFFFFF) != key && abs(r - kr) <= 8 && abs(g - kg) <= 8 && abs(b - kb) <= 8)
                        row[x] = (p & 0xFF000000) | key;
                }
            }
        }
        IDirectDrawSurface7_Unlock(s7, NULL);
    }
    in_fix--;
    IDirectDrawSurface7_Release(s7);
}

/* forras-feluletet a rajzolas elott javitunk, ha van atlatszo szine es meg nem javitottuk */
static void fix_source(IUnknown *src)
{
    IDirectDrawSurface7 *s7 = NULL;
    DDCOLORKEY ck;
    void *id;
    if (!src || in_fix) return;
    id = identity(src);
    if (is_fixed(id)) return;
    if (SUCCEEDED(IUnknown_QueryInterface(src, &IID_IDirectDrawSurface7, (void **)&s7)) && s7) {
        if (SUCCEEDED(IDirectDrawSurface7_GetColorKey(s7, DDCKEY_SRCBLT, &ck)))
            fix_pixels(src, ck.dwColorSpaceLowValue & 0xFFFFFF);
        IDirectDrawSurface7_Release(s7);
    }
    set_fixed(id, 1);
}
static void mark_dirty(IUnknown *s)
{
    if (s && !in_fix) set_fixed(identity(s), 0);
}

static HRESULT WINAPI h_SetColorKey(IUnknown *self, DWORD flags, LPDDCOLORKEY ck)
{
    HRESULT (WINAPI *orig)(IUnknown *, DWORD, LPDDCOLORKEY) = orig_of(self, 29);
    HRESULT r = orig ? orig(self, flags, ck) : DDERR_GENERIC;
    if (ck && (flags & DDCKEY_SRCBLT)) mark_dirty(self);   /* a kovetkezo rajzolaskor javul */
    return r;
}
static HRESULT WINAPI h_Blt(IUnknown *self, LPRECT dr, IUnknown *src, LPRECT sr, DWORD fl, LPDDBLTFX fx)
{
    HRESULT (WINAPI *orig)(IUnknown *, LPRECT, IUnknown *, LPRECT, DWORD, LPDDBLTFX) = orig_of(self, 5);
    if (src && (fl & DDBLT_KEYSRC)) fix_source(src);
    mark_dirty(self);
    return orig ? orig(self, dr, src, sr, fl, fx) : DDERR_GENERIC;
}
static HRESULT WINAPI h_BltFast(IUnknown *self, DWORD x, DWORD y, IUnknown *src, LPRECT sr, DWORD tr)
{
    HRESULT (WINAPI *orig)(IUnknown *, DWORD, DWORD, IUnknown *, LPRECT, DWORD) = orig_of(self, 7);
    if (src && (tr & DDBLTFAST_SRCCOLORKEY)) fix_source(src);
    mark_dirty(self);
    return orig ? orig(self, x, y, src, sr, tr) : DDERR_GENERIC;
}
static HRESULT WINAPI h_ReleaseDC(IUnknown *self, HDC dc)
{
    HRESULT (WINAPI *orig)(IUnknown *, HDC) = orig_of(self, 26);
    mark_dirty(self);
    return orig ? orig(self, dc) : DDERR_GENERIC;
}
static HRESULT WINAPI h_Unlock(IUnknown *self, void *p)
{
    HRESULT (WINAPI *orig)(IUnknown *, void *) = orig_of(self, 32);
    mark_dirty(self);
    return orig ? orig(self, p) : DDERR_GENERIC;
}

static void hook_surface_vt(IUnknown *s)
{
    hook_slot(s, 5, (void *)h_Blt);
    hook_slot(s, 7, (void *)h_BltFast);
    hook_slot(s, 26, (void *)h_ReleaseDC);
    hook_slot(s, 29, (void *)h_SetColorKey);
    hook_slot(s, 32, (void *)h_Unlock);
}

static HRESULT WINAPI h_CreateSurface(IUnknown *dd, void *desc, IUnknown **out, IUnknown *outer)
{
    HRESULT (WINAPI *orig)(IUnknown *, void *, IUnknown **, IUnknown *) = NULL;
    HRESULT r;
    int i;
    for (i = 0; i < cs_n; i++) if (cs_tab[i] == *(void **)dd) orig = cs_orig[i];
    if (!orig) return DDERR_GENERIC;
    r = orig(dd, desc, out, outer);
    if (SUCCEEDED(r) && out && *out) {
        static const IID *iids[] = { &IID_IDirectDrawSurface, &IID_IDirectDrawSurface2, &IID_IDirectDrawSurface3,
                                     &IID_IDirectDrawSurface4, &IID_IDirectDrawSurface7 };
        IUnknown *x;
        hook_surface_vt(*out);
        for (i = 0; i < 5; i++) {
            x = NULL;
            if (SUCCEEDED(IUnknown_QueryInterface(*out, iids[i], (void **)&x)) && x) {
                hook_surface_vt(x);
                IUnknown_Release(x);
            }
        }
        mark_dirty(*out);   /* uj felulet ugyanazon a cimen: ne higgyuk javitottnak */
    }
    return r;
}

static void hook_create_surface(IUnknown *dd)
{
    void **vt = *(void ***)dd;
    DWORD old;
    int i;
    for (i = 0; i < cs_n; i++) if (cs_tab[i] == vt) return;
    if (cs_n >= 8) return;
    if (!VirtualProtect(&vt[6], sizeof(void *), PAGE_READWRITE, &old)) return;
    cs_tab[cs_n] = vt; cs_orig[cs_n] = vt[6]; cs_n++;
    vt[6] = (void *)h_CreateSurface;
    VirtualProtect(&vt[6], sizeof(void *), old, &old);
}

static HRESULT WINAPI h_DirectDrawCreateEx(GUID *g, LPVOID *out, REFIID iid, IUnknown *outer)
{
    HRESULT r = o_DirectDrawCreateEx(g, out, iid, outer);
    dbglog("DirectDrawCreateEx r=%08lX", r);
    if (SUCCEEDED(r) && out && *out) {
        IUnknown *dd = *(IUnknown **)out, *x;
        static const IID *iids[] = { &IID_IDirectDraw, &IID_IDirectDraw2, &IID_IDirectDraw4, &IID_IDirectDraw7 };
        int i;
        hook_create_surface(dd);
        for (i = 0; i < 4; i++) {
            x = NULL;
            if (SUCCEEDED(IUnknown_QueryInterface(dd, iids[i], (void **)&x)) && x) {
                hook_create_surface(x);
                IUnknown_Release(x);
            }
        }
    }
    return r;
}

static FARPROC (WINAPI *o_GetProcAddress)(HMODULE, LPCSTR);
static FARPROC WINAPI h_GetProcAddress(HMODULE m, LPCSTR n)
{
    FARPROC r = o_GetProcAddress(m, n);
    if (HIWORD((DWORD_PTR)n) && (n[0]=='D' || n[0]=='G')) dbglog("GetProcAddress %s -> %p", n, r);
    if (r && HIWORD((DWORD_PTR)n) && !lstrcmpA(n, "DirectDrawCreateEx")) {
        o_DirectDrawCreateEx = (void *)r;
        return (FARPROC)h_DirectDrawCreateEx;
    }
    if (r && HIWORD((DWORD_PTR)n) && !lstrcmpA(n, "GetSystemMetrics")) {
        if (!o_GetSystemMetrics) o_GetSystemMetrics = (void *)r;
        return (FARPROC)h_GetSystemMetrics;
    }
    return r;
}


/* A jatekablak (TGamesForm) kinyujtasa a fo monitor teljes meretere */
static BOOL (WINAPI *o_SetWindowPos)(HWND, HWND, int, int, int, int, UINT);
static HWND (WINAPI *o_CreateWindowExA)(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID);

static int scr_w(void) { return o_GetSystemMetrics(SM_CXSCREEN); }
static int scr_h(void) { return o_GetSystemMetrics(SM_CYSCREEN); }

static BOOL is_games_form(HWND h)
{
    char cls[32];
    if (!h || !GetClassNameA(h, cls, sizeof cls)) return FALSE;
    return !lstrcmpA(cls, "TGamesForm");
}

static BOOL WINAPI h_SetWindowPos(HWND h, HWND after, int x, int y, int cx, int cy, UINT fl)
{
    if (is_games_form(h)) {
        x = 0; y = 0; cx = scr_w(); cy = scr_h();
        fl &= ~(SWP_NOMOVE | SWP_NOSIZE);
    }
    return o_SetWindowPos(h, after, x, y, cx, cy, fl);
}

static HWND WINAPI h_CreateWindowExA(DWORD ex, LPCSTR cls, LPCSTR name, DWORD st, int x, int y, int w, int hgt,
                                     HWND parent, HMENU menu, HINSTANCE inst, LPVOID param)
{
    if (HIWORD((DWORD_PTR)cls) && !lstrcmpA(cls, "TGamesForm")) {
        x = 0; y = 0; w = scr_w(); hgt = scr_h();
    }
    return o_CreateWindowExA(ex, cls, name, st, x, y, w, hgt, parent, menu, inst, param);
}


/* A jatek a terkep latható meretet (gorgetesi hatarok) a felbontas-beallitasbol szamolja:
   1024x768 -> szelesseg 1024 - bal panel, magassag 768 (1280x1024 hasonloan).
   Mivel a jatekablakot a teljes monitorra nyujtjuk, ezeket az ertekeket a monitor
   meretere allitjuk (0x543184-0x5431d4). A DXDraw Display ertekeit nem bantjuk. */
static void patch_imm_at(BYTE *base, DWORD va, int off, BYTE op, DWORD val)
{
    BYTE *p = base + (va - 0x400000);
    DWORD old;
    if (p[0] != op) return;
    if (!VirtualProtect(p + off, 4, PAGE_EXECUTE_READWRITE, &old)) return;
    *(DWORD *)(p + off) = val;
    VirtualProtect(p + off, 4, old, &old);
}

static void patch_resolution(BYTE *base)
{
    int w = o_GetSystemMetrics(SM_CXSCREEN), h = o_GetSystemMetrics(SM_CYSCREEN), i;
    for (i = 0; i < 20 && G->imm[i].va; i++)
        patch_imm_at(base, G->imm[i].va, G->imm[i].off, G->imm[i].op, G->imm[i].kind == 'W' ? w : h);
    dbglog("terkep nezet: %dx%d (%d konstans)", w, h, i);
}

/* ---- Nyelv: a Matrix kiadasban nehany jatekszoveg angolul maradt az exe-ben.
   Magyar modban (nincs locale\en\LC_MESSAGES\default.mo) ezeket magyarra csereljuk. */
static int lang_hu = -1;
static int is_hungarian(void)
{
    if (lang_hu < 0) {
        char path[MAX_PATH], *p;
        GetModuleFileNameA(NULL, path, MAX_PATH);
        p = path + lstrlenA(path);
        while (p > path && p[-1] != '\\') p--;
        lstrcpyA(p, "locale\\en\\LC_MESSAGES\\default.mo");
        lang_hu = GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES;
    }
    return lang_hu;
}

static const struct { UINT id; const wchar_t *hu; } hu_str[] = {
    { 65052, L"Egyj\u00e1t\u00e9kos m\u00f3d" },
    { 65053, L"T\u00f6bbj\u00e1t\u00e9kos m\u00f3d" },
    { 65054, L"Be\u00e1ll\u00edt\u00e1sok" },
    { 65055, L"Kil\u00e9p\u00e9s" },
    { 65088, L" egys\u00e9g: -10 mor\u00e1l \u00e9s ell\u00e1tm\u00e1ny" },
    { 65089, L" hely\u00f6rs\u00e9g" },
    { 65094, L" elfoglalja: " },
    { 65116, L"Magyar lelkesed\u00e9s: +" },
    { 65117, L"Osztr\u00e1k lelkesed\u00e9s: +" },
    { 65118, L"Osztr\u00e1k lelkesed\u00e9s: -" },
    { 65119, L"Magyar lelkesed\u00e9s: -" },
    { 65167, L"k\u00f6rny\u00e9ke: " },
    { 65210, L" visszavonul" },
    { 65211, L" visszavonul. " },
};

static const wchar_t *hu_lookup(UINT id)
{
    int i;
    if (!G || !G->hu_strings || !is_hungarian()) return NULL;
    for (i = 0; i < (int)(sizeof hu_str / sizeof hu_str[0]); i++)
        if (hu_str[i].id == id) return hu_str[i].hu;
    return NULL;
}

static int (WINAPI *o_LoadStringA)(HINSTANCE, UINT, LPSTR, int);
static int (WINAPI *o_LoadStringA2)(HINSTANCE, UINT, LPSTR, int);
static int (WINAPI *o_LoadStringW)(HINSTANCE, UINT, LPWSTR, int);

static int put_a(const wchar_t *w, LPSTR buf, int n)
{
    int r;
    if (!buf || n <= 0) return 0;
    r = WideCharToMultiByte(1250, 0, w, -1, buf, n, NULL, NULL);
    if (r <= 0) { buf[n - 1] = 0; return lstrlenA(buf); }
    return r - 1;
}
static int WINAPI h_LoadStringA(HINSTANCE h, UINT id, LPSTR buf, int n)
{
    const wchar_t *w = hu_lookup(id);
    if (w && n > 0) return put_a(w, buf, n);
    return o_LoadStringA(h, id, buf, n);
}
static int WINAPI h_LoadStringA2(HINSTANCE h, UINT id, LPSTR buf, int n)
{
    const wchar_t *w = hu_lookup(id);
    if (w && n > 0) return put_a(w, buf, n);
    return o_LoadStringA2(h, id, buf, n);
}
static int WINAPI h_LoadStringW(HINSTANCE h, UINT id, LPWSTR buf, int n)
{
    const wchar_t *w = hu_lookup(id);
    if (w && n > 0) {
        lstrcpynW(buf, w, n);
        return lstrlenW(buf);
    }
    return o_LoadStringW(h, id, buf, n);
}


/* ---- Ismeretlen kiadas: a cimeket futas kozben keressuk meg ---- */

/* A terkep-nezet felbontas-konstansai. Minden ismert 1848- es Pro Libertate-kiadasban ez a minta:
   mov edx,1024 / sub edx,[eax+48h] ... mov dword [reg],768 ... mov edx,1280 / sub ... / mov dword [reg],1024 */
static int find_view(const BYTE *c, DWORD n, DWORD va, imm_patch *out)
{
    static const DWORD w[2] = { 1024, 1280 }, h[2] = { 768, 1024 };
    DWORD i, p, k;
    int g, found = 0;
    for (i = 0; i + 0x80 < n; i++) {
        imm_patch t[4];
        p = i;
        for (g = 0; g < 2; g++) {
            for (k = 0; k < (g ? 0x20u : 1u); k++)
                if (c[p+k] == 0xBA && *(const DWORD *)(c+p+k+1) == w[g] && !memcmp(c+p+k+5, "\x2B\x50\x48", 3)) break;
            if (k == (g ? 0x20u : 1u)) break;
            p += k;
            t[2*g] = (imm_patch){ va + p, 0xBA, 1, 'W' };
            for (k = 8; k < 0x28; k++)
                if (c[p+k] == 0xC7 && c[p+k+1] < 8 && *(const DWORD *)(c+p+k+2) == h[g]) break;
            if (k == 0x28) break;
            p += k;
            t[2*g+1] = (imm_patch){ va + p, 0xC7, 2, 'H' };
            p += 6;
        }
        if (g < 2) continue;
        if (++found == 1) memcpy(out, t, sizeof t);
    }
    if (found != 1) out[0].va = 0;               /* nem egyertelmu: marad az eredeti nezet */
    return found == 1;
}

static BOOL detect_unknown(BYTE *base, IMAGE_NT_HEADERS *nt)
{
    static game_cfg u;
    IMAGE_DATA_DIRECTORY *dir = &nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    IMAGE_IMPORT_DESCRIPTOR *d = (IMAGE_IMPORT_DESCRIPTOR *)(base + dir->VirtualAddress);
    IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(nt);
    HMODULE us = GetModuleHandleA("user32.dll"), kr = GetModuleHandleA("kernel32.dll");
    struct { void *fn; DWORD *a, *b; } f[] = {
        { (void *)GetProcAddress(us, "GetSystemMetrics"), &u.gsm, NULL },
        { (void *)GetProcAddress(us, "SetWindowPos"),     &u.swp, NULL },
        { (void *)GetProcAddress(us, "CreateWindowExA"),  &u.cwe, NULL },
        { (void *)GetProcAddress(kr, "GetProcAddress"),   &u.gpa1, &u.gpa2 },
    };
    int i;
    if (!dir->VirtualAddress) return FALSE;
    for (; d->Name; d++) {
        const char *nm = (const char *)(base + d->Name);
        void **t = (void **)(base + d->FirstThunk);
        if (lstrcmpiA(nm, "user32.dll") && lstrcmpiA(nm, "kernel32.dll")) continue;
        for (; *t; t++)
            for (i = 0; i < 4; i++)
                if (f[i].fn && *t == f[i].fn) {
                    if (!*f[i].a) *f[i].a = (DWORD)((BYTE *)t - base);
                    else if (f[i].b && !*f[i].b) *f[i].b = (DWORD)((BYTE *)t - base);
                }
    }
    if (!u.gsm || !u.swp || !u.cwe || !u.gpa1) return FALSE;
    if (nt->OptionalHeader.ImageBase == 0x400000)          /* az elso szakasz a kod */
        find_view(base + s->VirtualAddress, s->Misc.VirtualSize, 0x400000 + s->VirtualAddress, u.imm);
    u.size_of_image = nt->OptionalHeader.SizeOfImage;
    G = &u;
    return TRUE;
}

#include "toborzas.h"
#include "hadjarat.h"

static void patch_iat(void)
{
    BYTE *base = (BYTE *)GetModuleHandleA(NULL);
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)base;
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + dos->e_lfanew);
    int i;
    void *dummy;
    for (i = 0; i < (int)(sizeof games / sizeof games[0]); i++)
        if (nt->OptionalHeader.SizeOfImage == games[i].size_of_image) G = &games[i];
    if (!G && !detect_unknown(base, nt)) return;
    if (*(DWORD_PTR *)(base + G->gsm) == 0) { G = NULL; return; }
    patch_slot(base, G->gsm, (void *)h_GetSystemMetrics, (void **)&o_GetSystemMetrics);
    patch_resolution(base);
    toborzas_indul(G->size_of_image);
    hadjarat_indul(base, nt);
    patch_slot(base, G->lsa1, (void *)h_LoadStringA, (void **)&o_LoadStringA);
    patch_slot(base, G->lsa2, (void *)h_LoadStringA2, (void **)&o_LoadStringA2);
    patch_slot(base, G->lsw, (void *)h_LoadStringW, (void **)&o_LoadStringW);
    patch_slot(base, G->swp, (void *)h_SetWindowPos, (void **)&o_SetWindowPos);
    patch_slot(base, G->cwe, (void *)h_CreateWindowExA, (void **)&o_CreateWindowExA);
    o_GetProcAddress = (void *)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcAddress");
    patch_slot(base, G->gpa1, (void *)h_GetProcAddress, &dummy);
    patch_slot(base, G->gpa2, (void *)h_GetProcAddress, &dummy);
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID p)
{
    (void)p;
    if (r == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(h);
        load_real();
        dbglog("--- v1848fx betoltve ---");
        patch_iat();
    }
    return TRUE;
}
