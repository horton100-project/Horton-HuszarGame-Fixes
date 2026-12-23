#include <string.h>
#include <stdlib.h>
#include "mag.h"
int m_osszeg(const MENTES *m) { long long s = 0; int i; for (i = 0; i < m->n - 3; i++) s += m->a[i]; return (int)((s - m->kihagy) % 2000); }
void m_lezar(MENTES *m) { m->a[m->n - 3] = m_osszeg(m); }
static const FORMA F_PL   = { J_PL,   49, 49, 17, 20,  1, 3, 8, 10, 11, 12, 13, 14, 22,   0, 4, 5, 21, 22, 17, 11, 26 };
static const FORMA F_HUN  = { J_HUN,  52, 50, 17, 26,  1, 3, 8, 10, 11, 12, 13, 14, -1,   0, 4, 5, 21, 22, 17, -1, 26 };
static const FORMA F_1848 = { J_1848, 18, 48,  2,  5,  1, 3, 8, 10, 11, 12, 13, 14, -1,   0, 4, 5, 21, 22, 17, 11, 7 };
#define HUN_VEGE  9579               /* a Hunyadi-mentes vegen allo, terkephez kotott resz hossza */
#define M48_VEGE  5143

/* a ket oldal egysegei es seregei egymas utan; igaz, ha a tomb hossza belefer */
static int retegek(MENTES *m, int p)
{
    const FORMA *f = m->f; const int *a = m->a; int s;
    for (s = 0; s < 2; s++) {
        int q = m->S[s], na = a[q + 1], nu = a[q + 2], g = a[q + 3];
        if (na < 0 || na > 999 || nu < 0 || nu > 9999 || g < 0 || g > 2000) return 0;
        m->U[s] = p; m->NU[s] = nu; p += f->RU * nu;
        m->A[s] = p; m->NA[s] = na; p += f->RA * na + f->RG * g;
        if (p > m->n) return 0;
    }
    m->C = p; return 1;
}
static int egysegek_jok(const MENTES *m)
{
    const FORMA *f = m->f; int s, i;
    for (s = 0; s < 2; s++) for (i = 0; i < m->NU[s]; i++) {
        const int *u = m->a + m->U[s] + f->RU * i;
        if (u[f->u_osztaly] < 1 || u[f->u_osztaly] > 9 || u[f->u_sereg] < 0 || u[f->u_sereg] > m->NA[s] + 1 || u[f->u_letsz] < 0) return 0;
    }
    return 1;
}
static int pl(MENTES *m, int *a, int n)
{
    static const int elt[2] = { 170, 70 };           /* v1.50/1.70 es v1.2 */
    int k, s, S0, r = M_NEM;
    if (n < 12000 || (a[0] != 2 && a[0] != 3)) return M_NEM;
    m->fajta = a[0];
    if (a[0] == 3) { m->W = 47; m->H = 109; m->V = 70; } else { m->W = 93; m->H = 49; m->V = 175; }
    for (k = 0; k < 2; k++) {
        S0 = elt[k]; m->datum = S0 - 27;
        if (a[1] == 1) { if (a[143] < 0 || a[143] > 200) continue; S0 += 1 + a[143]; m->datum = S0 - 27; }
        m->S[0] = S0; m->S[1] = S0 + 20;
        for (s = 0; s < 2; s++) if (a[S0 + 20 * s + 3] < 50) break;
        if (s < 2 || !retegek(m, S0 + 40)) continue;
        m->T = m->C + 26 * m->V;
        s = m->T + 2 * m->W * m->H + 33;
        if (s != n) { if (n > s) r = M_CSATA; continue; }
        return m_osszeg(m) == a[n - 3] ? M_OK : M_OSSZEG;
    }
    return r;
}
static int hun(MENTES *m, int *a, int n)
{
    int S0, v, k, i, h;
    if (n < 20000 || a[0] != 2) return M_NEM;
    m->fajta = 2; m->W = 57; m->H = 46;
    for (S0 = 40; S0 < 400; S0++) {
        if (a[S0] < 1 || a[S0] > 2 || a[S0 + 26] < 1 || a[S0 + 26] > 2) continue;
        m->S[0] = S0; m->S[1] = S0 + 26; m->datum = S0 - 15;
        if (!retegek(m, S0 + 52 + 100)) continue;
        v = n - m->C - HUN_VEGE;
        if (v < 26 * 50 || v > 26 * 400 || v % 26 || !egysegek_jok(m)) continue;
        m->V = v / 26; m->T = m->C + v;
        /* a fejlec utani 100-as tombben hetente csokkeno visszaszamlalok vannak (17-19.), ezeket a jatek
           nem szamolja az osszegbe; ha a tomb mas eleme sem nulla, azt is elfogadjuk, ha ugy jon ki */
        for (k = 0, h = m->S[1] + 26; k < 3; k++) {
            m->kihagy = 0;
            if (k < 2) for (i = k ? 0 : 17; i < (k ? 100 : 20); i++) m->kihagy += a[h + i];
            if (m_osszeg(m) == a[n - 3]) return M_OK;
        }
        return M_OSSZEG;
    }
    return M_NEM;
}
static int h48(MENTES *m, int *a, int n)
{
    int S0;
    if (n < 6000) return M_NEM;
    m->fajta = 1; m->W = 63; m->H = 36; m->V = 75;
    for (S0 = 10; S0 < 200; S0++) {
        if (a[S0] < 1 || a[S0] > 2 || a[S0 + 5] < 1 || a[S0 + 5] > 2) continue;
        m->S[0] = S0; m->S[1] = S0 + 5; m->datum = S0 - 11;
        if (!retegek(m, S0 + 10) || m->C + M48_VEGE != n || !egysegek_jok(m)) continue;
        m->T = m->C + 7 * m->V;               /* a varosok utan a sancok tablaja */
        return m_osszeg(m) == a[n - 3] ? M_OK : M_OSSZEG;
    }
    return M_NEM;
}
int m_ertelmez(MENTES *m, int *a, int n)
{
    int r, r2;
    memset(m, 0, sizeof *m); m->a = a; m->n = n;
    m->f = &F_PL; m->jatek = J_PL; if ((r = pl(m, a, n)) == M_OK || r == M_OSSZEG) return r;
    m->f = &F_HUN; m->jatek = J_HUN; if ((r2 = hun(m, a, n)) != M_NEM) return r2;
    m->f = &F_1848; m->jatek = J_1848; if ((r2 = h48(m, a, n)) != M_NEM) return r2;
    return r;
}
static int letszam_osztaly(int c) { return c >= 1 && c <= 3 ? c - 1 : -1; }
void m_sereg(const MENTES *m, int o, int i, SEREG *s)
{
    const FORMA *f = m->f; const int *a = m->a, *u; int k, e[4] = { 0 };
    s->p = m->A[o] + f->RA * i; s->tab = a[s->p + f->a_tab]; s->x = a[s->p + f->a_x]; s->y = a[s->p + f->a_y]; s->or = f->a_or >= 0 && a[s->p + f->a_or] == 1;
    s->db = s->letsz[0] = s->letsz[1] = s->letsz[2] = 0;
    for (k = 0; k < m->NU[o]; k++) {
        int c;
        u = a + m->U[o] + f->RU * k;
        if (u[f->u_sereg] != i + 1) continue;
        s->db++;
        if ((c = letszam_osztaly(u[f->u_osztaly])) >= 0) s->letsz[c] += u[f->u_letsz];
        e[0] += u[f->u_mor]; e[1] += u[f->u_kesz]; e[2] += u[f->u_tap]; e[3] += u[f->u_ell];
    }
    k = s->db ? s->db : 1;
    s->mor = (e[0] + k / 2) / k; s->kesz = (e[1] + k / 2) / k; s->tap = (e[2] + k / 2) / k; s->ell = (e[3] + k / 2) / k;
}
/* teljes letszam: a Pro Libertatenal ismert (500 fo, 6 agyu), mashol a tarolt szazalekbol szamoljuk */
static int teljes(const MENTES *m, const int *u)
{
    const FORMA *f = m->f; int c = u[f->u_osztaly], l = u[f->u_letsz], p = f->u_szaz >= 0 ? u[f->u_szaz] : 0, t;
    if (m->jatek == J_PL) return c == 3 ? 6 : 500;
    if (p > 0 && p <= 100 && l > 0) {
        t = (l * 100 + p / 2) / p;
        if (t > 50) t = (t + 5) / 10 * 10;
        return t;
    }
    if (m->jatek == J_1848) return c == 1 ? 2000 : c == 3 ? 8 : 4000;
    return l;                                        /* ismeretlen: nem nyulunk hozza */
}
void m_javit(MENTES *m, int o, int i, int mor, int kesz, int tap, int ell, int tele)
{
    const FORMA *f = m->f; int *a = m->a, *u, k, egyezik = 0; SEREG s;
    m_sereg(m, o, i, &s);
    /* a seregnel tarolt letszam csak kijelzett ertek; csak akkor igazitjuk, ha eddig is egyezett */
    if (f->a_osszeg >= 0) egyezik = a[s.p + f->a_osszeg] == s.letsz[0] && a[s.p + f->a_osszeg + 1] == s.letsz[1] && a[s.p + f->a_osszeg + 2] == s.letsz[2];
    for (k = 0; k < m->NU[o]; k++) {
        u = a + m->U[o] + f->RU * k;
        if (u[f->u_sereg] != i + 1) continue;
        if (tap >= 0) u[f->u_tap] = tap;
        if (mor >= 0) { u[f->u_mor] = mor; if (f->u_mormax >= 0 && u[f->u_mormax] < mor) u[f->u_mormax] = mor; }
        if (kesz >= 0) u[f->u_kesz] = kesz;
        if (ell >= 0) u[f->u_ell] = ell;
        if (tele) { u[f->u_letsz] = teljes(m, u); if (f->u_szaz >= 0) u[f->u_szaz] = 100; }
    }
    if (egyezik) { m_sereg(m, o, i, &s); for (k = 0; k < 3; k++) a[s.p + f->a_osszeg + k] = s.letsz[k]; }
}
int m_foglalt(const MENTES *m, int x, int y, int ki)  /* bit0: 1. oldal, bit1: 2. oldal serege all itt */
{
    const FORMA *f = m->f; int o, i, r = 0;
    for (o = 0; o < 2; o++) for (i = 0; i < m->NA[o]; i++) {
        int p = m->A[o] + f->RA * i;
        if (p != ki && m->a[p + f->a_x] == x && m->a[p + f->a_y] == y) r |= 1 << o;
    }
    return r;
}
int m_gazda(const MENTES *m, int varos) { return m->a[m->C + m->f->RV * varos]; }
int m_mehet(const MENTES *m, int o, int i, int x, int y, const unsigned char *ter, const int (*var)[2])
{
    int k, p = m->A[o] + m->f->RA * i;
    if (x < 0 || y < 0 || x >= m->W || y >= m->H) return H_NINCSMEZO;
    if (ter && ter[y * m->W + x] == 5) return H_VIZ;
    if (ter && ter[y * m->W + x] == 4) return H_HEGY;          /* magas hegy: a jatekban sem all ott soha sereg */
    if (m_foglalt(m, x, y, p) & (o ? 1 : 2)) return H_ELLENSEG;
    if (var) for (k = 0; k < m->V; k++) if (var[k][0] == x && var[k][1] == y && m_gazda(m, k) != o + 1) return H_VAROS;
    return H_OK;
}
int m_kotott(const MENTES *m, int o, int i, const unsigned char *ter)     /* H_ORSEG, H_HAJON vagy H_OK, ha elmozdithato */
{
    const FORMA *f = m->f; const int *a = m->a + m->A[o] + f->RA * i; int x = a[f->a_x], y = a[f->a_y];
    if (a[f->a_or] == 1) return H_ORSEG;
    if (x < 0 || y < 0 || x >= m->W || y >= m->H || (ter && ter[y * m->W + x] == 5)) return H_HAJON;
    return H_OK;
}
int m_mozgat(MENTES *m, int o, int i, int x, int y, const unsigned char *ter, const int (*var)[2])
{
    const FORMA *f = m->f; int *a = m->a, p = m->A[o] + f->RA * i, rx = a[p + f->a_x], ry = a[p + f->a_y], h, c;
    if ((h = m_kotott(m, o, i, ter)) != H_OK) return h;
    if (x == rx && y == ry) return H_OK;
    if ((h = m_mehet(m, o, i, x, y, ter, var)) != H_OK) return h;
    a[p + f->a_x] = a[p + f->a_x2] = x; a[p + f->a_y] = a[p + f->a_y2] = y;
    /* sancok: mezonkent ket szam (szint, oldal). A Pro Libertatenal az elhagyott sanc megszunik, az 1848-nal
       megmarad; az uj helyen a sereg csak a sajat oldala sancat veheti at */
    if (m->jatek == J_PL && !m_foglalt(m, rx, ry, -1)) { c = m->T + 2 * (rx * m->H + ry); a[c] = a[c + 1] = 0; }
    c = m->T + 2 * (x * m->H + y); if (a[c + 1] != o + 1) a[c] = a[c + 1] = 0;
    return H_OK;
}
static void szomszed(int x, int y, int k, int *u, int *v)
{
    static const int dx[6] = { 0, 0, -1, 1, -1, 1 }, p0[6] = { 1, -1, -1, -1, 0, 0 }, p1[6] = { 1, -1, 0, 0, 1, 1 };
    *u = x + dx[k]; *v = y + (x & 1 ? p1[k] : p0[k]);
}
int m_szomszed(int x1, int y1, int x2, int y2) { int k, u, v; for (k = 0; k < 6; k++) { szomszed(x1, y1, k, &u, &v); if (u == x2 && v == y2) return 1; } return 0; }
int m_melle(const MENTES *m, int o, int i, int vx, int vy, const unsigned char *ter, const int (*var)[2], int *x, int *y)
{
    int k, u, v;
    for (k = 0; k < 6; k++) {
        szomszed(vx, vy, k, &u, &v);
        if (m_mehet(m, o, i, u, v, ter, var) == H_OK && !m_foglalt(m, u, v, m->A[o] + m->f->RA * i)) { *x = u; *y = v; return 1; }
    }
    return 0;
}

/* ---- uj seregek es egysegek, torles: az oldal tombjei egymas utan allnak, ezert uj tombot epitunk */
int m_teljes(const MENTES *m, int o, int tipus)
{
    const FORMA *f = m->f; int k, t, leg = 0;
    for (k = 0; k < m->NU[o]; k++) { const int *u = m->a + m->U[o] + f->RU * k; if (u[0] == tipus && u[f->u_letsz] > 0 && (t = teljes(m, u)) > leg) leg = t; }
    for (k = 0; k < m->mintdb[o]; k++) { const int *u = m->mint[o] + f->RU * k; if (u[0] == tipus && u[f->u_letsz] > 0 && (t = teljes(m, u)) > leg) leg = t; }
    return leg;
}
int *m_tiszt(const MENTES *m, int o, int tab)
{
    const FORMA *f = m->f; if (tab < 1 || tab > m->a[m->S[o] + 3]) return NULL;
    return m->a + m->A[o] + f->RA * m->NA[o] + f->RG * (tab - 1);
}
/* a kesz tomb ellenorzo osszege; igaz, ha a jatek is el tudja olvasni */
static int lezar_uj(const MENTES *m, int *b, int n) { MENTES u; int r = m_ertelmez(&u, b, n); if (r != M_OK && r != M_OSSZEG) return 0; u.kihagy = m->kihagy; m_lezar(&u); return m_ertelmez(&u, b, n) == M_OK && u.jatek == m->jatek; }
static void osszeg_ir(MENTES *u, int o, int i, int kell) { SEREG s; int k; m_sereg(u, o, i, &s); u->a[s.p + 9] = s.db; if (kell) for (k = 0; k < 3; k++) u->a[s.p + 11 + k] = s.letsz[k]; }
int *m_bovit(const MENTES *m, int o, int i, int tab, int x, int y, const UJEGYSEG *e, int n, const int ert[4], const EZRED *kat, int katdb, int *ujhossz, int *hiba)
{
    const FORMA *f = m->f; const int *a = m->a; int k, j, db = 0, uj = i < 0, p1, p2, q, *b, *w, szamol = 0; long tav, legk = 1L << 30; const int *ms = NULL; char *foglalt; MENTES u; SEREG s;
    *hiba = U_HIBA;
    for (k = 0; k < n; k++) db += e[k].db;
    if (uj && m->NA[o] >= MAX_SEREG) { *hiba = U_SOKSEREG; return NULL; }
    if (m->NU[o] + db > MAX_EGYSEG) { *hiba = U_SOKEGYSEG; return NULL; }
    if (uj) {                                          /* minta: a legkozelebbi mozgo sereg (utanpotlas, mozgaspont) */
        for (k = 0; k < m->NA[o]; k++) { m_sereg(m, o, k, &s); if (s.or || s.y < 0) continue; tav = (long)(s.x - x) * (s.x - x) + (long)(s.y - y) * (s.y - y); if (tav < legk) { legk = tav; ms = a + s.p; } }
        if (!ms) { *hiba = U_NINCSMINTA; return NULL; }
    }
    b = calloc(m->n + db * f->RU + f->RA, sizeof(int)); foglalt = calloc(katdb + 1, 1); if (!b || !foglalt) { free(b); free(foglalt); return NULL; }
    if (m->jatek != J_1848) for (j = 0; j < 2; j++) for (k = 0; k < m->NU[j]; k++) { int id = a[m->U[j] + f->RU * k + 29]; if (id >= 1 && id <= katdb) foglalt[id] = 1; }
    p1 = m->U[o] + f->RU * m->NU[o]; p2 = m->A[o] + f->RA * m->NA[o];
    memcpy(b, a, p1 * sizeof(int)); q = p1;
    for (k = 0; k < n; k++) {
        const int *mu = NULL; int sorsz = 0, t = m_teljes(m, o, e[k].tipus);
        for (j = 0; j < m->NU[o]; j++) { const int *v = a + m->U[o] + f->RU * j; if (v[0] != e[k].tipus) continue; if (v[2] > sorsz) sorsz = v[2]; if (!mu || (mu[7] != e[k].nemzet && v[7] == e[k].nemzet)) mu = v; }
        if (!mu || mu[7] != e[k].nemzet) for (j = 0; j < m->mintdb[o]; j++) { const int *v = m->mint[o] + f->RU * j; if (v[0] == e[k].tipus && (!mu || v[7] == e[k].nemzet)) { mu = v; if (v[7] == e[k].nemzet) break; } }
        for (j = 0; j < k; j++) if (e[j].tipus == e[k].tipus) sorsz += e[j].db;
        if (!mu || !t) { free(b); free(foglalt); *hiba = U_NINCSMINTA; return NULL; }
        for (j = 0; j < e[k].db; j++, q += f->RU) {
            int l = e[k].letsz < 1 ? 1 : e[k].letsz > t ? t : e[k].letsz, id, kor;
            w = b + q; memcpy(w, mu, f->RU * sizeof(int)); w[2] = ++sorsz; w[f->u_sereg] = uj ? m->NA[o] + 1 : i + 1;
            w[f->u_letsz] = l; w[f->u_szaz] = (l * 100 + t / 2) / t; if (w[f->u_szaz] < 1) w[f->u_szaz] = 1;
            w[f->u_mor] = ert[0]; w[f->u_kesz] = ert[1]; w[f->u_tap] = ert[2]; w[f->u_ell] = ert[3]; if (f->u_mormax >= 0 && m->jatek == J_PL) w[f->u_mormax] = ert[0];
            w[17] = 0;
            if (m->jatek != J_1848) for (kor = 0, id = 0; kor < 4 && !id; kor++) for (id = katdb; id > 0; id--)       /* meg nem hasznalt, valodi ezrednev */
                if (!foglalt[id] && kat[id - 1].tipus == w[0] && kat[id - 1].oldal == o + 1 && (kor & 1 || !kat[id - 1].kesobb) && (kor > 1 || kat[id - 1].nemzet == w[7])) { foglalt[id] = 1; w[29] = id; break; }
        }
    }
    free(foglalt);
    memcpy(b + q, a + p1, (p2 - p1) * sizeof(int)); q += p2 - p1;
    if (uj) {
        w = b + q; memcpy(w, ms, f->RA * sizeof(int)); q += f->RA;
        w[f->a_tab] = tab; w[f->a_x] = w[f->a_x2] = x; w[f->a_y] = w[f->a_y2] = y; w[f->a_or] = 0; w[18] = w[19] = w[20] = 0; w[25] = w[26] = w[27] = w[28] = 0;
        if (m->jatek != J_1848) w[10] = w[11] = w[12] = w[13] = 0;
        szamol = m->jatek == J_1848;
    } else { m_sereg(m, o, i, &s); szamol = m->jatek == J_1848 || (a[s.p + 11] + a[s.p + 12] + a[s.p + 13] > 0 && a[s.p + 11] == s.letsz[0] && a[s.p + 12] == s.letsz[1] && a[s.p + 13] == s.letsz[2]); }
    memcpy(b + q, a + p2, (m->n - p2) * sizeof(int)); q += m->n - p2;
    b[m->S[o] + 1] += uj; b[m->S[o] + 2] += db;
    if (m_ertelmez(&u, b, q) == M_NEM) { free(b); return NULL; }
    osszeg_ir(&u, o, uj ? u.NA[o] - 1 : i, szamol);
    if (uj && (w = m_tiszt(&u, o, tab)) != NULL) w[0] = 1;
    if (uj) { j = u.T + 2 * (x * u.H + y); if (b[j + 1] != o + 1) b[j] = b[j + 1] = 0; }        /* idegen sanc nem maradhat alatta */
    if (!lezar_uj(m, b, q)) { free(b); return NULL; }
    *ujhossz = q; *hiba = U_OK; return b;
}
int *m_torol(const MENTES *m, int o, int i, int *ujhossz)
{
    const FORMA *f = m->f; const int *a = m->a; int *b, k, q, db = 0, p2 = m->A[o] + f->RA * m->NA[o]; MENTES u; SEREG s;
    if (i < 0 || i >= m->NA[o]) return NULL;
    m_sereg(m, o, i, &s); if (s.or || !(b = calloc(m->n, sizeof(int)))) return NULL;
    memcpy(b, a, m->U[o] * sizeof(int)); q = m->U[o];
    for (k = 0; k < m->NU[o]; k++) {
        const int *v = a + m->U[o] + f->RU * k; if (v[f->u_sereg] == i + 1) { db++; continue; }
        memcpy(b + q, v, f->RU * sizeof(int)); if (v[f->u_sereg] > i + 1) b[q + f->u_sereg]--;
        q += f->RU;
    }
    memcpy(b + q, a + m->A[o], f->RA * i * sizeof(int)); q += f->RA * i;
    memcpy(b + q, a + m->A[o] + f->RA * (i + 1), f->RA * (m->NA[o] - i - 1) * sizeof(int)); q += f->RA * (m->NA[o] - i - 1);
    memcpy(b + q, a + p2, (m->n - p2) * sizeof(int)); q += m->n - p2;
    b[m->S[o] + 1]--; b[m->S[o] + 2] -= db;
    if (m_ertelmez(&u, b, q) == M_NEM) { free(b); return NULL; }
    for (k = 0; k < u.V; k++) { int *v = b + u.C + f->RV * k; if (v[0] == o + 1 && v[3] > i + 1 && v[3] <= m->NA[o]) v[3]--; }      /* a varosok a varorsegukre sorszammal hivatkoznak */
    if (u.jatek == J_PL && !m_foglalt(&u, s.x, s.y, -1) && s.x >= 0 && s.y >= 0 && s.x < u.W && s.y < u.H) { k = u.T + 2 * (s.x * u.H + s.y); b[k] = b[k + 1] = 0; }
    if (!lezar_uj(m, b, q)) { free(b); return NULL; }
    *ujhossz = q; return b;
}
int *m_atir(const MENTES *m, int o, int i, int tab, const int *rek, const char *ki, int *ujhossz)
{
    const FORMA *f = m->f; const int *a = m->a; int *b, *w, k, q, db = 0, marad = 0, szamol, p1 = m->U[o] + f->RU * m->NU[o]; MENTES u; SEREG s;
    if (i < 0 || i >= m->NA[o]) return NULL;
    m_sereg(m, o, i, &s);
    for (k = 0; k < m->NU[o]; k++) if (a[m->U[o] + f->RU * k + f->u_sereg] == i + 1) { if (ki[k]) db++; else marad++; }
    if (!marad || !(b = calloc(m->n, sizeof(int)))) return NULL;
    szamol = m->jatek == J_1848 || (a[s.p + 11] + a[s.p + 12] + a[s.p + 13] > 0 && a[s.p + 11] == s.letsz[0] && a[s.p + 12] == s.letsz[1] && a[s.p + 13] == s.letsz[2]);
    memcpy(b, a, m->U[o] * sizeof(int)); q = m->U[o];
    for (k = 0; k < m->NU[o]; k++) {
        int az = a[m->U[o] + f->RU * k + f->u_sereg] == i + 1; if (az && ki[k]) continue;
        memcpy(b + q, (az ? rek : a + m->U[o]) + f->RU * k, f->RU * sizeof(int)); q += f->RU;
    }
    memcpy(b + q, a + p1, (m->n - p1) * sizeof(int)); q += m->n - p1; b[m->S[o] + 2] -= db;
    if (m_ertelmez(&u, b, q) == M_NEM) { free(b); return NULL; }
    if (tab != s.tab) { b[u.A[o] + f->RA * i + f->a_tab] = tab; if ((w = m_tiszt(&u, o, tab)) != NULL) w[0] = 1; }
    osszeg_ir(&u, o, i, szamol);
    if (!lezar_uj(m, b, q)) { free(b); return NULL; }
    *ujhossz = q; return b;
}
