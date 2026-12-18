/*
 * v1848fx.dll - Windows 10/11 compatibility fix for the game "1848" (Hussar Games, 2006,
 * Matrix Games / Battlefront freeware edition, version 1.3).
 *
 * Loaded by the patched executable (1848_ablakos.exe) in place of version.dll.
 *  - forwards the version.dll API to the system DLL
 *  - shows only the primary monitor to the game (multi-monitor fix)
 *  - stretches the game window to the full primary monitor and adjusts the
 *    game's internal resolution values accordingly
 *  - fixes colour-key transparency of 16-bit sprites on 32-bit surfaces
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
#define RVA_GetSystemMetrics 0x2f268c

static void patch_slot(BYTE *base, DWORD rva, void *nw, void **orig)
{
    void **slot = (void **)(base + rva);
    DWORD old;
    if (!VirtualProtect(slot, sizeof(void *), PAGE_READWRITE, &old)) return;
    *orig = *slot;
    *slot = nw;
    VirtualProtect(slot, sizeof(void *), old, &old);
}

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
static void *vt_tab[MAXVT];
static void *vt_orig[MAXVT];
static int vt_n;
static void *cs_tab[8], *cs_orig[8];
static int cs_n;
static HRESULT (WINAPI *o_DirectDrawCreateEx)(GUID *, LPVOID *, REFIID, IUnknown *);

static void *orig_for(void *vt)
{
    int i;
    for (i = 0; i < vt_n; i++) if (vt_tab[i] == vt) return vt_orig[i];
    return NULL;
}

static void fix_pixels(IUnknown *surf, DWORD key)
{
    IDirectDrawSurface7 *s7 = NULL;
    DDSURFACEDESC2 sd;
    DWORD x, y;
    int kr = (key >> 16) & 255, kg = (key >> 8) & 255, kb = key & 255;
    if (FAILED(IUnknown_QueryInterface(surf, &IID_IDirectDrawSurface7, (void **)&s7)) || !s7) return;
    ZeroMemory(&sd, sizeof sd);
    sd.dwSize = sizeof sd;
    if (SUCCEEDED(IDirectDrawSurface7_Lock(s7, NULL, &sd, DDLOCK_WAIT, NULL))) {
        DWORD fixed = 0, exact = 0, first = sd.lpSurface ? *(DWORD *)sd.lpSurface : 0;
        if (sd.ddpfPixelFormat.dwRGBBitCount == 32 && sd.lpSurface) {
            for (y = 0; y < sd.dwHeight; y++) {
                DWORD *row = (DWORD *)((BYTE *)sd.lpSurface + y * sd.lPitch);
                for (x = 0; x < sd.dwWidth; x++) {
                    DWORD p = row[x];
                    int r = (p >> 16) & 255, g = (p >> 8) & 255, b = p & 255;
                    if ((p & 0xFFFFFF) == key) exact++;
                    else if (abs(r - kr) <= 8 && abs(g - kg) <= 8 && abs(b - kb) <= 8) {
                        row[x] = (p & 0xFF000000) | key; fixed++;
                    }
                }
            }
        }
        IDirectDrawSurface7_Unlock(s7, NULL);
        dbglog("SetColorKey key=%06lX %lux%lu bpp=%lu pix0=%08lX exact=%lu fixed=%lu", key, sd.dwWidth, sd.dwHeight,
             sd.ddpfPixelFormat.dwRGBBitCount, first, exact, fixed);
    } else dbglog("SetColorKey key=%06lX lock failed", key);
    IDirectDrawSurface7_Release(s7);
}

static HRESULT WINAPI h_SetColorKey(IUnknown *self, DWORD flags, LPDDCOLORKEY ck)
{
    HRESULT (WINAPI *orig)(IUnknown *, DWORD, LPDDCOLORKEY) = orig_for(*(void **)self);
    dbglog("SetColorKey call flags=%lX ck=%s raw=%08lX", flags, ck ? "y" : "n", ck ? ck->dwColorSpaceLowValue : 0);
    if (ck && (flags & DDCKEY_SRCBLT))
        fix_pixels(self, ck->dwColorSpaceLowValue & 0xFFFFFF);
    return orig ? orig(self, flags, ck) : DDERR_GENERIC;
}

static void hook_vtable_slot(void *obj, int idx, void *nw)
{
    void **vt = *(void ***)obj;
    DWORD old;
    if (orig_for(vt) || vt_n >= MAXVT) return;
    if (!VirtualProtect(&vt[idx], sizeof(void *), PAGE_READWRITE, &old)) return;
    vt_tab[vt_n] = vt;
    vt_orig[vt_n] = vt[idx];
    vt_n++;
    vt[idx] = nw;
    VirtualProtect(&vt[idx], sizeof(void *), old, &old);
}

static HRESULT WINAPI h_CreateSurface(IUnknown *dd, void *desc, IUnknown **out, IUnknown *outer)
{
    HRESULT (WINAPI *orig)(IUnknown *, void *, IUnknown **, IUnknown *) = NULL;
    HRESULT r;
    int i;
    for (i = 0; i < cs_n; i++) if (cs_tab[i] == *(void **)dd) orig = cs_orig[i];
    if (!orig) return DDERR_GENERIC;
    r = orig(dd, desc, out, outer);
    dbglog("CreateSurface r=%08lX", r);
    if (SUCCEEDED(r) && out && *out) {
        IUnknown *s1 = NULL, *s7 = NULL;
        hook_vtable_slot(*out, 29, (void *)h_SetColorKey);
        if (SUCCEEDED(IUnknown_QueryInterface(*out, &IID_IDirectDrawSurface, (void **)&s1)) && s1) {
            hook_vtable_slot(s1, 29, (void *)h_SetColorKey);
            IUnknown_Release(s1);
        }
        if (SUCCEEDED(IUnknown_QueryInterface(*out, &IID_IDirectDrawSurface7, (void **)&s7)) && s7) {
            hook_vtable_slot(s7, 29, (void *)h_SetColorKey);
            IUnknown_Release(s7);
        }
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
    if (!VirtualProtect(&vt[6], sizeof(void *), PAGE_READWRITE, &old)) { dbglog("VirtualProtect hiba"); return; }
    cs_tab[cs_n] = vt; cs_orig[cs_n] = vt[6]; cs_n++;
    vt[6] = (void *)h_CreateSurface;
    VirtualProtect(&vt[6], sizeof(void *), old, &old);
    dbglog("CreateSurface hook vt=%p", vt);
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

#define RVA_GetProcAddress1 0x2f21e8
#define RVA_GetProcAddress2 0x2f2360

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

#define RVA_SetWindowPos 0x2f2574
#define RVA_CreateWindowExA 0x2f252c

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
    int w = o_GetSystemMetrics(SM_CXSCREEN), h = o_GetSystemMetrics(SM_CYSCREEN);
    patch_imm_at(base, 0x54318d, 1, 0xBA, w);   /* mov edx, 1024  -> w */
    patch_imm_at(base, 0x5431a8, 2, 0xC7, h);   /* mov [eax], 768 -> h */
    patch_imm_at(base, 0x5431b9, 1, 0xBA, w);   /* mov edx, 1280  -> w */
    patch_imm_at(base, 0x5431d4, 2, 0xC7, h);   /* mov [eax], 1024 -> h */
    dbglog("terkep nezet: %dx%d", w, h);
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
    if (!is_hungarian()) return NULL;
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

#define RVA_LoadStringA1 0x2f2250
#define RVA_LoadStringW  0x2f261c
#define RVA_LoadStringA2 0x2f2620

static void patch_iat(void)
{
    BYTE *base = (BYTE *)GetModuleHandleA(NULL);
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)base;
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + dos->e_lfanew);
    /* csak a vart exe-n dolgozunk (meret ellenorzes) */
    if (nt->OptionalHeader.SizeOfImage != 0x3DB000) return;
    if (*(DWORD_PTR *)(base + RVA_GetSystemMetrics) == 0) return;
    patch_slot(base, RVA_GetSystemMetrics, (void *)h_GetSystemMetrics, (void **)&o_GetSystemMetrics);
    patch_resolution(base);
    patch_slot(base, RVA_LoadStringA1, (void *)h_LoadStringA, (void **)&o_LoadStringA);
    patch_slot(base, RVA_LoadStringA2, (void *)h_LoadStringA2, (void **)&o_LoadStringA2);
    patch_slot(base, RVA_LoadStringW, (void *)h_LoadStringW, (void **)&o_LoadStringW);
    patch_slot(base, RVA_SetWindowPos, (void *)h_SetWindowPos, (void **)&o_SetWindowPos);
    patch_slot(base, RVA_CreateWindowExA, (void *)h_CreateWindowExA, (void **)&o_CreateWindowExA);
    o_GetProcAddress = (void *)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcAddress");
    {
        void *dummy;
        patch_slot(base, RVA_GetProcAddress1, (void *)h_GetProcAddress, &dummy);
        patch_slot(base, RVA_GetProcAddress2, (void *)h_GetProcAddress, &dummy);
    }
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
