/* A terkepes nezet: a jatek sajat, telepitett terkepkepere rajzolja a varosokat es a seregeket.
   A szerk.c resze (annak valtozoit hasznalja). Copyright (c) 2026 Szilvasi David, MIT License. UTF-8 */
/* SZINTEK: nagyitas 100, 50, 25, 12,5 % */
static struct { HBITMAP b[SZINTEK]; int w, h, jatek; } gT = { { 0 }, 0, 0, -1 };   /* jatek: melyik mappahoz/hadszinterhez toltottuk */
static int gZ = 2, gOx, gOy;              /* nagyitasi szint; a kep bal felso sarka a szint kepkockaiban */
static int gKo = -1, gKi;                 /* a kijelolt sereg */
static int gEx = -1, gEy = -1;            /* az eger alatti mezo */
static short (*gEredeti[2])[2];           /* a seregek helye megnyitaskor */

static void mezo_px(int x, int y, int *px, int *py) { *px = x * 63 + 42; *py = y * 72 + 36 + (x & 1) * 36; }    /* a mezo kozepe a teljes kepen */
static int px_mezo(int px, int py, int *mx, int *my)
{
    int x, y, bx = -1, by = -1, a, b; long d, leg = 1L << 30;
    for (x = px / 63 - 2; x <= px / 63 + 1; x++) for (y = py / 72 - 2; y <= py / 72 + 1; y++) {
        if (x < 0 || y < 0 || x >= m.W || y >= m.H) continue;
        mezo_px(x, y, &a, &b); d = (long)(a - px) * (a - px) + (long)(b - py) * (b - py); if (d < leg) { leg = d; bx = x; by = y; }
    }
    *mx = bx; *my = by; return leg < 60 * 60;
}
static HBITMAP ujkep(int w, int h, HDC *d)
{
    BITMAPINFO i = { { sizeof(BITMAPINFOHEADER) } }; void *p; HBITMAP b; HDC s = GetDC(NULL);
    i.bmiHeader.biWidth = w; i.bmiHeader.biHeight = -h; i.bmiHeader.biPlanes = 1; i.bmiHeader.biBitCount = 24;
    b = CreateDIBSection(s, &i, DIB_RGB_COLORS, &p, NULL, 0); *d = NULL;
    if (b) { *d = CreateCompatibleDC(s); SelectObject(*d, b); }
    ReleaseDC(NULL, s); return b;
}
static void terkep_torol(void) { int i; for (i = 0; i < SZINTEK; i++) { if (gT.b[i]) DeleteObject(gT.b[i]); gT.b[i] = NULL; } gT.jatek = -1; }
/* Pro Libertate, Hunyadi: DXG\palyaN0.jpg */
static int kep_jpg(const wchar_t *f)
{
    GdiplusStartupInput be = { 1 }; ULONG_PTR tk; GpImage *k = NULL; GpGraphics *g = NULL; UINT w = 0, h = 0; HDC d = NULL; int ok = 0;
    if (GdiplusStartup(&tk, &be, NULL)) return 0;
    if (!GdipLoadImageFromFile(f, &k) && !GdipGetImageWidth(k, &w) && !GdipGetImageHeight(k, &h) && w > 500 && h > 500 && w < 20000 && h < 20000 && (gT.b[0] = ujkep(w, h, &d)) != NULL) {
        if (!GdipCreateFromHDC(d, &g)) { ok = !GdipDrawImageRectI(g, k, 0, 0, w, h); GdipDeleteGraphics(g); }
        gT.w = w; gT.h = h; DeleteDC(d);
    }
    if (k) GdipDisposeImage(k);
    GdiplusShutdown(tk); return ok;
}
/* 1848: a DXG\grafika.dxg kepgyujtemeny "terkep16" nevu, tomoritetlen 16 bites BMP-je */
static int kep_dxg(const wchar_t *f)
{
    HANDLE h = CreateFileW(f, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL), t; const unsigned char *b, *v, *p, *q; DWORD n; int ok = 0; HDC d;
    if (h == INVALID_HANDLE_VALUE) return 0;
    n = GetFileSize(h, NULL); t = CreateFileMappingW(h, NULL, PAGE_READONLY, 0, 0, NULL);
    if (t && (b = MapViewOfFile(t, FILE_MAP_READ, 0, 0, 0)) != NULL) {
        v = b + n;
        for (p = b; !ok && p + 1000 < v && (p = memchr(p, 't', v - p - 1000)) != NULL; p++) {
            if (memcmp(p, "terkep16", 8)) continue;
            for (q = p; q < p + 600; q++) if (q[0] == 'B' && q[1] == 'M' && q[14] == 40 && !q[15]) {
                BITMAPFILEHEADER fh; BITMAPINFOHEADER ih; memcpy(&fh, q, sizeof fh); memcpy(&ih, q + 14, sizeof ih);
                if (ih.biWidth < 500 || ih.biHeight < 500 || ih.biWidth > 20000 || ih.biHeight > 20000 || ih.biBitCount != 16 || (unsigned long long)(q - b) + fh.bfOffBits + ((ih.biWidth * 2 + 3) & ~3) * (unsigned long long)ih.biHeight > n) break;
                if ((gT.b[0] = ujkep(ih.biWidth, ih.biHeight, &d)) != NULL) {
                    BITMAPINFO *bi = calloc(1, sizeof ih + 16); if (bi) { memcpy(bi, q + 14, sizeof ih + 12); ok = StretchDIBits(d, 0, 0, ih.biWidth, ih.biHeight, 0, 0, ih.biWidth, ih.biHeight, q + fh.bfOffBits, bi, DIB_RGB_COLORS, SRCCOPY) > 0; free(bi); }
                    gT.w = ih.biWidth; gT.h = ih.biHeight; DeleteDC(d);
                }
                break;
            }
        }
        UnmapViewOfFile(b);
    }
    if (t) CloseHandle(t);
    CloseHandle(h); return ok;
}
static void terkep_be(void)               /* csak akkor tolt, ha masik jatek vagy hadszinter kell */
{
    wchar_t u[UT + 40]; int i, ok, kod; HCURSOR c;
    if (!gVan || gJa < 0) return;
    kod = gJa * 10 + (PLM ? m.fajta : 0); if (gT.jatek == kod) return;
    terkep_torol(); gT.w = m.W * 63 + 21; gT.h = m.H * 72 + 36; c = SetCursor(LoadCursorW(NULL, (LPCWSTR)IDC_WAIT));
    if (m.jatek == J_1848) { _snwprintf(u, UT + 39, L"%ls\\DXG\\grafika.dxg", gJ[gJa]); ok = kep_dxg(u); }
    else { _snwprintf(u, UT + 39, L"%ls\\DXG\\palya%d0.jpg", gJ[gJa], PLM ? m.fajta : 2); ok = kep_jpg(u); }
    if (!ok && gT.b[0]) { DeleteObject(gT.b[0]); gT.b[0] = NULL; }
    for (i = 1; gT.b[0] && i < SZINTEK; i++) {
        HDC a = CreateCompatibleDC(NULL), b; HGDIOBJ r = SelectObject(a, gT.b[i - 1]);
        if ((gT.b[i] = ujkep(gT.w >> i, gT.h >> i, &b)) != NULL) { SetStretchBltMode(b, HALFTONE); SetBrushOrgEx(b, 0, 0, NULL); StretchBlt(b, 0, 0, gT.w >> i, gT.h >> i, a, 0, 0, (gT.w >> i) << 1, (gT.h >> i) << 1, SRCCOPY); DeleteDC(b); }
        SelectObject(a, r); DeleteDC(a);
    }
    gT.jatek = kod; SetCursor(c); if (!gT.b[0]) allapot(0, L"A játék térképét nem tudom betölteni, ezért csak a mezők rácsa látszik.");
}
static void terkep_hatar(void)
{
    RECT r; int w = gT.w >> gZ, h = gT.h >> gZ; GetClientRect(hw[K_TERKEP], &r);
    gOx = w <= r.right ? -(r.right - w) / 2 : gOx < 0 ? 0 : gOx > w - r.right ? w - r.right : gOx;
    gOy = h <= r.bottom ? -(r.bottom - h) / 2 : gOy < 0 ? 0 : gOy > h - r.bottom ? h - r.bottom : gOy;
}
static void terkep_rajz(void) { if (hw[K_TERKEP]) InvalidateRect(hw[K_TERKEP], NULL, FALSE); }
static void terkep_kozep(int x, int y) { RECT r; int px, py; GetClientRect(hw[K_TERKEP], &r); mezo_px(x, y, &px, &py); gOx = (px >> gZ) - r.right / 2; gOy = (py >> gZ) - r.bottom / 2; terkep_hatar(); terkep_rajz(); }
static void nagyit(int uj, int cx, int cy)      /* a (cx;cy) pont a helyen marad */
{
    int px, py; if (uj < 0 || uj >= SZINTEK || uj == gZ) return;
    px = (gOx + cx) << gZ; py = (gOy + cy) << gZ; gZ = uj; gOx = (px >> gZ) - cx; gOy = (py >> gZ) - cy; terkep_hatar(); terkep_rajz();
    EnableWindow(hw[K_ZBE], gZ > 0); EnableWindow(hw[K_ZKI], gZ < SZINTEK - 1);
}
static void nagyit_gomb(int d) { RECT r; GetClientRect(hw[K_TERKEP], &r); nagyit(gZ + d, r.right / 2, r.bottom / 2); }

/* ---- kijeloles: a sereglistaval kozos */
static int lista_sor(int o, int i) { LVFINDINFOW f = { 0 }; f.flags = LVFI_PARAM; f.lParam = o << 16 | i; return ListView_FindItem(hw[K_SL], -1, &f); }
static void sereg_kijelol(int o, int i)
{
    int r; gTolt++; ListView_SetItemState(hw[K_SL], -1, 0, LVIS_SELECTED); gKo = o; gKi = i;
    if (o >= 0 && (r = lista_sor(o, i)) >= 0) { ListView_SetItemState(hw[K_SL], r, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED); ListView_EnsureVisible(hw[K_SL], r, FALSE); }
    gTolt--; terkep_rajz();
}
static void kijeloles_atvesz(void)        /* a listaban jeloltek ki mast */
{
    int r = ListView_GetNextItem(hw[K_SL], -1, LVNI_SELECTED); LPARAM p; if (gTolt) return;
    if (r < 0) gKo = -1; else { p = adat(hw[K_SL], r); gKo = (int)(p >> 16); gKi = p & 0xffff; }
}
static int latszo(const SEREG *s) { return s->x >= 0 && s->y >= 0 && s->x < m.W && s->y < m.H && (!s->or || Button_GetCheck(hw[K_ORSEGEK]) == BST_CHECKED); }
static void eredeti_tarol(void)
{
    int o, i; SEREG s;
    for (o = 0; o < 2; o++) { free(gEredeti[o]); gEredeti[o] = calloc(m.NA[o] + 1, sizeof *gEredeti[o]); for (i = 0; gEredeti[o] && i < m.NA[o]; i++) { m_sereg(&m, o, i, &s); gEredeti[o][i][0] = (short)s.x; gEredeti[o][i][1] = (short)s.y; } }
    gKo = -1; gH.mod = 0; gEx = gEy = -1;
}
static int varos_itt(int x, int y) { int i; if (gVanVar[FX]) for (i = 0; i < m.V; i++) if (gVar[FX][i][0] == x && gVar[FX][i][1] == y) return i; return -1; }

static void terkep_kezdo(void)            /* a kijelolt (vagy az elso mozgathato) sereg legyen kozepen */
{
    static wchar_t volt[UT]; SEREG s; int o, i;
    if (!gVan || TabCtrl_GetCurSel(gFul) != 1) return;
    if (gKo >= 0) { m_sereg(&m, gKo, gKi, &s); if (s.y >= 0) terkep_kozep(s.x, s.y); return; }
    if (!lstrcmpiW(volt, gNyitva)) { terkep_hatar(); terkep_rajz(); return; }
    wcscpy(volt, gNyitva);
    for (o = 0; o < 2; o++) for (i = 0; i < m.NA[o]; i++) { m_sereg(&m, o, i, &s); if (!s.or && m_kotott(&m, o, i, gTer[FX]) == H_OK) { terkep_kozep(s.x, s.y); return; } }
    terkep_kozep(m.W / 2, m.H / 2);
}

/* ---- rajzolas */
static const COLORREF OSZIN[3] = { RGB(24, 94, 168), RGB(178, 34, 34), RGB(110, 110, 110) };
static void hatszog(HDC d, int cx, int cy, COLORREF c, int vast)
{
    POINT p[7]; int k; static const int ex[7] = { -42, -21, 21, 42, 21, -21, -42 }, ey[7] = { 0, -36, -36, 0, 36, 36, 0 }; HPEN t = CreatePen(PS_SOLID, vast, c); HGDIOBJ r = SelectObject(d, t);
    for (k = 0; k < 7; k++) { p[k].x = cx + (ex[k] >> gZ); p[k].y = cy + (ey[k] >> gZ); }
    Polyline(d, p, 7); SelectObject(d, r); DeleteObject(t);
}
static int gSzel;                         /* a rajzolt nezet szelessege: a feliratok ne logjanak ki */
static void cimke(HDC d, int x, int y, const wchar_t *t, COLORREF hatter, COLORREF betu)       /* (x;y): a felso el kozepe */
{
    SIZE s; RECT r; HBRUSH b = CreateSolidBrush(hatter); int n = (int)wcslen(t);
    GetTextExtentPoint32W(d, t, n, &s);
    if (x > -S(20) && x < gSzel + S(20)) { if (x - s.cx / 2 < S(4)) x = s.cx / 2 + S(4); if (x + s.cx / 2 > gSzel - S(4)) x = gSzel - S(4) - s.cx / 2; }
    SetRect(&r, x - s.cx / 2 - S(3), y, x + (s.cx + 1) / 2 + S(3), y + s.cy); FillRect(d, &r, b); DeleteObject(b);
    SetTextColor(d, betu); TextOutW(d, x - s.cx / 2, y, t, n);
}
static void zaszlo(HDC d, int x, int y, int o, int m2, int kijelolt)        /* x;y: kozep, m2: fel szelesseg */
{
    HBRUSH b = CreateSolidBrush(OSZIN[o]); HPEN t = CreatePen(PS_SOLID, kijelolt ? S(3) : S(1), kijelolt ? RGB(255, 214, 0) : RGB(255, 255, 255)); HGDIOBJ r1 = SelectObject(d, b), r2 = SelectObject(d, t);
    Rectangle(d, x - m2, y - m2 * 2 / 3, x + m2 + 1, y + m2 * 2 / 3 + 1); SelectObject(d, r1); SelectObject(d, r2); DeleteObject(b); DeleteObject(t);
}
static void letszam_szoveg(const SEREG *s, wchar_t *b)
{
    int n = 0; b[0] = 0;
    if (s->letsz[1]) n += swprintf(b + n, 30, L"%d gy", s->letsz[1]);
    if (s->letsz[0]) n += swprintf(b + n, 30, L"%ls%d l", n ? L", " : L"", s->letsz[0]);
    if (s->letsz[2]) n += swprintf(b + n, 30, L"%ls%d á", n ? L", " : L"", s->letsz[2]);
    if (!n) wcscpy(b, L"üres");
}
static const wchar_t *mozgat_uzenet(int h)
{
    return h == H_ORSEG ? L"várőrség, nem mozdítható" : h == H_HAJON ? L"hajón van, nem helyezhető át" : h == H_VIZ ? L"víz, ide nem tehető" : h == H_HEGY ? L"járhatatlan hegy" : h == H_ELLENSEG ? L"ellenséges sereg áll itt" : h == H_VAROS ? L"nem a saját városa" : h == H_NINCSMEZO ? L"nincs ilyen mező" : L"ide teheted";
}
static void terkep_fest(HDC d, int W, int Hh)
{
    int i, o, k, x, y, cx, cy, xx, yy; SEREG s; wchar_t b[600]; RECT r = { 0, 0, W, Hh }; unsigned char *db = calloc(m.W * m.H + 1, 1);
#define KEP(mx, my) (mezo_px(mx, my, &x, &y), cx = (x >> gZ) - gOx, cy = (y >> gZ) - gOy)
#define BENT (cx > -S(90) && cy > -S(60) && cx < W + S(90) && cy < Hh + S(60))
    gSzel = W; FillRect(d, &r, GetStockObject(DKGRAY_BRUSH)); SetBkMode(d, TRANSPARENT); SelectObject(d, gFt);
    if (gT.b[gZ]) { HDC a = CreateCompatibleDC(d); HGDIOBJ e = SelectObject(a, gT.b[gZ]); BitBlt(d, 0, 0, W, Hh, a, gOx, gOy, SRCCOPY); if (gOx < 0 || gOy < 0) { r.left = 0; r.right = -gOx; if (gOx < 0) FillRect(d, &r, GetStockObject(DKGRAY_BRUSH)); } SelectObject(a, e); DeleteDC(a); }
    else for (xx = 0; xx < m.W; xx++) for (yy = 0; yy < m.H; yy++) { KEP(xx, yy); if (BENT) hatszog(d, cx, cy, gTer[FX] && gTer[FX][yy * m.W + xx] == 5 ? RGB(90, 140, 170) : RGB(150, 150, 150), 1); }
    /* varosok: a gazda szinevel; a nevet csak ott irjuk ki, ahol a jatek kepen nincs rajta */
    if (gVanVar[FX]) for (i = 0; i < m.V; i++) {
        k = m_gazda(&m, i); KEP(gVar[FX][i][0], gVar[FX][i][1]); if (!BENT) continue;
        { int n = gZ == 0 ? S(8) : gZ == 1 ? S(6) : S(4); HBRUSH e = CreateSolidBrush(OSZIN[k == 1 || k == 2 ? k - 1 : 2]); HPEN t = CreatePen(PS_SOLID, 1, RGB(255, 255, 255)); HGDIOBJ r1 = SelectObject(d, e), r2 = SelectObject(d, t);
          int ey = cy + (gZ < 2 ? (24 >> gZ) : 0), ex = cx + (gZ < 2 ? (24 >> gZ) : 0); Ellipse(d, ex - n, ey - n, ex + n + 1, ey + n + 1); SelectObject(d, r1); SelectObject(d, r2); DeleteObject(e); DeleteObject(t); }
        if (m.jatek == J_1848 && gZ < 2) cimke(d, cx, cy - (36 >> gZ) - S(10), varosnev(i), RGB(245, 236, 208), RGB(40, 30, 10));
    }
    /* honnan hova: az ebben a szerkesztesben athelyezett seregek */
    for (o = 0; o < 2; o++) for (i = 0; gEredeti[o] && i < m.NA[o]; i++) {
        HPEN t; HGDIOBJ e; m_sereg(&m, o, i, &s); if (gEredeti[o][i][0] == s.x && gEredeti[o][i][1] == s.y) continue;
        t = CreatePen(PS_SOLID, S(3), RGB(255, 214, 0)); e = SelectObject(d, t); KEP(gEredeti[o][i][0], gEredeti[o][i][1]); hatszog(d, cx, cy, RGB(255, 214, 0), S(2)); MoveToEx(d, cx, cy, NULL); KEP(s.x, s.y); LineTo(d, cx, cy); SelectObject(d, e); DeleteObject(t);
    }
    /* seregek; egy mezon tobb is allhat: eltolva, legfelul a kijelolt */
    for (k = 0; k < 2; k++) for (o = 0; o < 2; o++) for (i = 0; i < m.NA[o]; i++) {
        int kij = o == gKo && i == gKi, n, n2; if (kij != k) continue;
        m_sereg(&m, o, i, &s); if (!latszo(&s) && !kij) continue;
        if (s.x < 0 || s.y < 0 || s.x >= m.W || s.y >= m.H) continue;
        KEP(s.x, s.y); n2 = db ? db[s.x * m.H + s.y]++ : 0; if (!BENT) continue;
        if (gH.mod == 3 && kij) { hatszog(d, cx, cy, OSZIN[o], S(2)); continue; }
        n = gZ == 0 ? S(16) : gZ == 1 ? S(11) : gZ == 2 ? S(6) : S(4); if (s.or) n = n * 2 / 3;
        if (kij) hatszog(d, cx, cy, RGB(255, 214, 0), S(3)); else if (n2 > 4) continue;
        cx += kij ? 0 : n2 * S(4); cy -= (kij ? 0 : n2 * S(4)) + (s.or ? (24 >> gZ) : 0); zaszlo(d, cx, cy, o, n, kij);
        if ((gZ < 2 && !s.or && !n2) || kij) {
            wchar_t *p; lstrcpynW(b, tabnev(o, s.tab), 60); if (!kij && (p = wcschr(b, L' ')) != NULL && wcsncmp(b, L"Kinevezett", 10)) *p = 0;
            if (!wcsncmp(b, L"Kinevezett tiszt", 16) && !kij) swprintf(b, 40, L"tiszt (%d)", s.tab);
            cimke(d, cx, cy + n * 2 / 3 + S(2), b, OSZIN[o], RGB(255, 255, 255));
            if (gZ == 0 || kij) { TEXTMETRICW t; GetTextMetricsW(d, &t); letszam_szoveg(&s, b); cimke(d, cx, cy + n * 2 / 3 + S(2) + t.tmHeight, b, RGB(255, 255, 255), RGB(20, 20, 20)); }
        }
    }
    if (gZ < 3 && db) for (xx = 0; xx < m.W; xx++) for (yy = 0; yy < m.H; yy++) if (db[xx * m.H + yy] > 1) { KEP(xx, yy); if (BENT) { swprintf(b, 20, L"%d", db[xx * m.H + yy]); cimke(d, cx - (gZ == 0 ? S(26) : gZ == 1 ? S(19) : S(12)), cy - S(9), b, RGB(255, 255, 255), RGB(0, 0, 0)); } }
    if (gUjMod && gEx >= 0) {              /* uj sereg helyenek kivalasztasa */
        int h0 = m_mehet(&m, 0, -1, gEx, gEy, gTer[FX], var()), h1 = m_mehet(&m, 1, -1, gEx, gEy, gTer[FX], var()), jo = h0 == H_OK || h1 == H_OK; COLORREF c = jo ? RGB(30, 170, 60) : RGB(220, 30, 30);
        KEP(gEx, gEy); hatszog(d, cx, cy, c, S(4)); cimke(d, cx, cy + S(14), jo ? L"új sereg ide" : mozgat_uzenet(h0), c, RGB(255, 255, 255));
    }
    /* huzas kozben: hova kerulne, es lehet-e */
    if (gH.mod == 3 && gKo >= 0) {
        int h = m_mehet(&m, gKo, gKi, gH.hx, gH.hy, gTer[FX], var()); COLORREF c = h == H_OK ? RGB(30, 170, 60) : RGB(220, 30, 30);
        KEP(gH.hx, gH.hy); hatszog(d, cx, cy, c, S(4)); zaszlo(d, cx, cy, gKo, S(14), 1); cimke(d, cx, cy + S(14), mozgat_uzenet(h), c, RGB(255, 255, 255));
    }
    /* felso sav: a kijelolt sereg adatai */
    if (gKo >= 0) {
        wchar_t hl[420]; int n = 0; TEXTMETRICW t; RECT q; HBRUSH e = CreateSolidBrush(RGB(252, 252, 246));
        m_sereg(&m, gKo, gKi, &s); hely(&s, hl); GetTextMetricsW(d, &t);
        for (o = 0; o < 2; o++) for (i = 0; i < m.NA[o]; i++) { SEREG z; if (o == gKo && i == gKi) continue; m_sereg(&m, o, i, &z); n += z.x == s.x && z.y == s.y; }
        SetRect(&q, S(6), S(6), S(6) + S(300), S(6) + t.tmHeight * (n ? 6 : 5) + S(10)); FillRect(d, &q, e); FrameRect(d, &q, GetStockObject(GRAY_BRUSH)); DeleteObject(e);
        xx = q.left + S(8); yy = q.top + S(5); SetTextColor(d, OSZIN[gKo]); _snwprintf(b, 599, L"%ls%ls – %ls", tabnev(gKo, s.tab), s.or ? L" (várőrség)" : L"", oldal(gKo)); TextOutW(d, xx, yy, b, (int)wcslen(b)); yy += t.tmHeight;
        SetTextColor(d, RGB(30, 30, 30)); TextOutW(d, xx, yy, hl, (int)wcslen(hl)); yy += t.tmHeight;
        swprintf(b, 300, L"Gyalogos: %d   Lovas: %d   Ágyú: %d", s.letsz[1], s.letsz[0], s.letsz[2]); TextOutW(d, xx, yy, b, (int)wcslen(b)); yy += t.tmHeight;
        swprintf(b, 300, L"Morál: %d   Készenlét: %d", s.mor, s.kesz); TextOutW(d, xx, yy, b, (int)wcslen(b)); yy += t.tmHeight;
        swprintf(b, 300, L"Tapasztalat: %d   Ellátmány: %d", s.tap, s.ell); TextOutW(d, xx, yy, b, (int)wcslen(b)); yy += t.tmHeight;
        if (n) { swprintf(b, 300, L"Még %d sereg áll itt: kattints újra a mezőre.", n); SetTextColor(d, RGB(120, 80, 0)); TextOutW(d, xx, yy, b, (int)wcslen(b)); }
    }
    /* also sav: az eger alatti mezo es a jelmagyarazat */
    {
        static const wchar_t *const TN[6] = { L"síkság", L"erdő", L"mocsár", L"dombság", L"magas hegy", L"víz" }; int n, v; TEXTMETRICW t; HBRUSH e = CreateSolidBrush(RGB(40, 40, 40)); GetTextMetricsW(d, &t);
        SetRect(&r, 0, Hh - t.tmHeight - S(4), W, Hh); FillRect(d, &r, e); DeleteObject(e); yy = r.top + S(2); xx = S(8);
        for (o = 0; o < 2; o++) { SIZE z; zaszlo(d, xx + S(8), yy + t.tmHeight / 2, o, S(7), 0); xx += S(20); SetTextColor(d, RGB(255, 255, 255)); n = (int)wcslen(oldal(o)); TextOutW(d, xx, yy, oldal(o), n); GetTextExtentPoint32W(d, oldal(o), n, &z); xx += z.cx + S(14); }
        if (gEx >= 0) {
            n = gTer[FX] ? gTer[FX][gEy * m.W + gEx] % 100 : -1; v = varos_itt(gEx, gEy);
            _snwprintf(b, 599, L"%d;%d  %ls%ls%ls", gEx, gEy, n >= 0 && n < 6 ? TN[n] : n == 6 ? L"erdő" : L"", v >= 0 ? L"  –  " : L"", v >= 0 ? varosnev(v) : L"");
            if (v >= 0 && (k = m_gazda(&m, v)) >= 1 && k <= 2) { wcscat(b, L", gazdája: "); wcscat(b, oldal(k - 1)); }
        } else wcscpy(b, VAROSOK ? L"Húzd a sereget az új helyére. Jobb gomb egy városon: kié legyen. Görgő: nagyítás, üres helyen húzva: a térkép mozgatása." : L"Húzd a sereget az egérrel az új helyére. Görgő: nagyítás, üres helyen húzva: a térkép mozgatása.");
        SetTextColor(d, RGB(255, 236, 170)); TextOutW(d, xx, yy, b, (int)wcslen(b));
    }
    free(db);
}
/* a mezon allo seregek kozul a kovetkezo (ujabb kattintasra a tobbi is sorra kerul) */
static int sereg_itt(int x, int y, int *so, int *si)
{
    int o, i, elso = 0, utana = 0; SEREG s;
    for (o = 0; o < 2; o++) for (i = 0; i < m.NA[o]; i++) {
        m_sereg(&m, o, i, &s); if (s.x != x || s.y != y || (!latszo(&s) && !(o == gKo && i == gKi))) continue;
        if (!elso) { *so = o; *si = i; elso = 1; }
        if (utana) { *so = o; *si = i; return 1; }
        if (o == gKo && i == gKi) utana = 1;
    }
    return elso;
}
static LRESULT CALLBACK terkep_ablak(HWND w, UINT u, WPARAM p, LPARAM l)
{
    int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l), a, b, o, i; SEREG s;
    switch (u) {
    case WM_ERASEBKGND: return 1;
    case WM_GETDLGCODE: return DLGC_WANTARROWS;
    case WM_SIZE: terkep_hatar(); terkep_rajz(); return 0;
    case WM_PAINT: { PAINTSTRUCT q; HDC d = BeginPaint(w, &q), k; RECT r; HBITMAP z; HGDIOBJ e; GetClientRect(w, &r); k = CreateCompatibleDC(d); z = CreateCompatibleBitmap(d, r.right, r.bottom); e = SelectObject(k, z);
        if (gVan) terkep_fest(k, r.right, r.bottom); else FillRect(k, &r, GetStockObject(DKGRAY_BRUSH));
        BitBlt(d, 0, 0, r.right, r.bottom, k, 0, 0, SRCCOPY); SelectObject(k, e); DeleteObject(z); DeleteDC(k); EndPaint(w, &q); return 0; }
    case WM_LBUTTONDBLCLK:                 /* a kijelolt sereg szerkesztese */
        if (gVan && !gUjMod && gKo >= 0 && px_mezo((gOx + x) << gZ, (gOy + y) << gZ, &a, &b)) { m_sereg(&m, gKo, gKi, &s); if (s.x == a && s.y == b) { PostMessageW(gW, WM_COMMAND, K_SZERKSER, 0); return 0; } }
        /* fallthrough */
    case WM_LBUTTONDOWN:
        SetFocus(w); if (!gVan) return 0;
        if (gUjMod) { if (px_mezo((gOx + x) << gZ, (gOy + y) << gZ, &a, &b)) uj_sereg_ide(a, b); return 0; }
        gH.x0 = x; gH.y0 = y; gH.ox = gOx; gH.oy = gOy; gH.mod = 1; SetCapture(w);
        if (px_mezo((gOx + x) << gZ, (gOy + y) << gZ, &a, &b)) {
            if (gKo >= 0) { m_sereg(&m, gKo, gKi, &s); if (s.x == a && s.y == b) { gH.mod = 2; return 0; } }       /* a mar kijelolt sereget fogtak meg */
            if (sereg_itt(a, b, &o, &i)) { gH.mod = 4; sereg_kijelol(o, i); }
        }
        return 0;
    case WM_MOUSEMOVE: {
        int van; TRACKMOUSEEVENT t = { sizeof t, TME_LEAVE, w, 0 }; if (!gVan) return 0;
        van = px_mezo((gOx + x) << gZ, (gOy + y) << gZ, &a, &b); if (!van) a = b = -1;
        if ((gH.mod == 2 || gH.mod == 4) && (abs(x - gH.x0) > S(5) || abs(y - gH.y0) > S(5)) && gKo >= 0) {
            int h = m_kotott(&m, gKo, gKi, gTer[FX]);
            if (h != H_OK) { gH.mod = 5; allapot(0, L"%ls: %ls.", tabnev(gKo, m.a[m.A[gKo] + m.f->RA * gKi + m.f->a_tab]), mozgat_uzenet(h)); } else gH.mod = 3;
        }
        if (gH.mod == 1 && (gH.ox != gOx || gH.oy != gOy || abs(x - gH.x0) > S(3) || abs(y - gH.y0) > S(3))) { gOx = gH.ox - (x - gH.x0); gOy = gH.oy - (y - gH.y0); terkep_hatar(); terkep_rajz(); }
        if (gH.mod == 3) {                 /* a szelen a terkep magatol gordul */
            RECT r; int e = S(28), v = gOx, f = gOy; GetClientRect(w, &r); if (x < e) gOx -= S(24); if (x > r.right - e) gOx += S(24); if (y < e) gOy -= S(24); if (y > r.bottom - e) gOy += S(24);
            terkep_hatar(); if (v != gOx || f != gOy) { terkep_rajz(); SetTimer(w, 1, 60, NULL); } else KillTimer(w, 1);
        }
        if (gH.mod == 3 && van) { gH.hx = a; gH.hy = b; }
        if (a != gEx || b != gEy) { gEx = a; gEy = b; terkep_rajz(); }
        TrackMouseEvent(&t); return 0; }
    case WM_TIMER: KillTimer(w, 1); if (gH.mod == 3) { POINT q; GetCursorPos(&q); ScreenToClient(w, &q); SendMessageW(w, WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(q.x, q.y)); } return 0;
    case WM_MOUSELEAVE: if (!gH.mod) { gEx = gEy = -1; terkep_rajz(); } return 0;
    case WM_LBUTTONUP: {
        int mod = gH.mod; gH.mod = 0; if (GetCapture() == w) ReleaseCapture();
        if (mod == 3 && gKo >= 0) { m_sereg(&m, gKo, gKi, &s); if (s.x != gH.hx || s.y != gH.hy) mozgat(gH.hx, gH.hy, -1); }
        else if (mod == 2 && px_mezo((gOx + x) << gZ, (gOy + y) << gZ, &a, &b) && sereg_itt(a, b, &o, &i)) sereg_kijelol(o, i);      /* a kovetkezo sereg ugyanott */
        else if (mod == 1 && abs(x - gH.x0) <= S(3) && abs(y - gH.y0) <= S(3)) sereg_kijelol(-1, 0);
        terkep_rajz(); return 0; }
    case WM_RBUTTONUP: if (gVan && !gH.mod && VAROSOK && px_mezo((gOx + x) << gZ, (gOy + y) << gZ, &a, &b) && (i = varos_itt(a, b)) >= 0) varos_menu(i); return 0;
    case WM_CAPTURECHANGED: if (gH.mod) { gH.mod = 0; terkep_rajz(); } return 0;
    case WM_MOUSEWHEEL: { POINT q = { x, y }; ScreenToClient(w, &q); nagyit(gZ + (GET_WHEEL_DELTA_WPARAM(p) > 0 ? -1 : 1), q.x, q.y); return 0; }
    case WM_KEYDOWN:
        if (p == VK_ESCAPE && gUjMod) { gUjMod = 0; allapot(1, L"Nem vettél fel új sereget."); terkep_rajz(); return 0; }
        if (p == VK_DELETE) { PostMessageW(gW, WM_COMMAND, K_TORSEREG, 0); return 0; }
        a = S(80); if (p == VK_LEFT) gOx -= a; else if (p == VK_RIGHT) gOx += a; else if (p == VK_UP) gOy -= a; else if (p == VK_DOWN) gOy += a;
        else if (p == VK_ESCAPE && gH.mod == 3) { gH.mod = 0; ReleaseCapture(); } else break;
        terkep_hatar(); terkep_rajz(); return 0;
    }
    return DefWindowProcW(w, u, p, l);
}
