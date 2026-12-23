#include "mag.h"
int m_osszeg(const MENTES *m) { long long s = 0; int i; for (i = 0; i < m->n - 3; i++) s += m->a[i]; return (int)(s % 2000); }
void m_lezar(MENTES *m) { m->a[m->n - 3] = m_osszeg(m); }
int m_ertelmez(MENTES *m, int *a, int n)
{
    static const int elt[2] = { 170, 70 };           /* v1.50/1.70 es v1.2 */
    int k, s, p, S0, r = M_NEM;
    m->a = a; m->n = n;
    if (n < 12000 || (a[0] != 2 && a[0] != 3)) return M_NEM;
    m->fajta = a[0];
    if (a[0] == 3) { m->W = 47; m->H = 109; m->V = 70; } else { m->W = 93; m->H = 49; m->V = 175; }
    for (k = 0; k < 2; k++) {
        S0 = elt[k]; m->datum = S0 - 27;
        if (a[1] == 1) { if (a[143] < 0 || a[143] > 200) continue; S0 += 1 + a[143]; m->datum = S0 - 27; }
        p = S0 + 40;
        for (s = 0; s < 2; s++) {
            int q = S0 + 20 * s;
            m->S[s] = q;
            if (a[q + 1] < 0 || a[q + 1] > 999 || a[q + 2] < 0 || a[q + 2] > 9999 || a[q + 3] < 50 || a[q + 3] > 2000) break;
            m->U[s] = p; m->NU[s] = a[q + 2]; p += REK * a[q + 2];
            m->A[s] = p; m->NA[s] = a[q + 1]; p += REK * a[q + 1] + 17 * a[q + 3];
            if (p > n) break;
        }
        if (s < 2) continue;
        m->C = p; m->T = p + 26 * m->V;
        s = m->T + 2 * m->W * m->H + 33;
        if (s != n) { if (n > s) r = M_CSATA; continue; }
        return m_osszeg(m) == a[n - 3] ? M_OK : M_OSSZEG;
    }
    return r;
}
void m_sereg(const MENTES *m, int o, int i, SEREG *s)
{
    const int *a = m->a, *u; int k, e[4] = { 0 };
    s->p = m->A[o] + REK * i; s->tab = a[s->p]; s->x = a[s->p + 4]; s->y = a[s->p + 5]; s->or = a[s->p + 17] == 1;
    s->db = s->letsz[0] = s->letsz[1] = s->letsz[2] = 0;
    for (k = 0; k < m->NU[o]; k++) {
        u = a + m->U[o] + REK * k;
        if (u[3] != i + 1) continue;
        s->db++;
        if (u[1] >= 1 && u[1] <= 3) s->letsz[u[1] - 1] += u[13];
        e[0] += u[10]; e[1] += u[11]; e[2] += u[8]; e[3] += u[12];
    }
    k = s->db ? s->db : 1;
    s->mor = (e[0] + k / 2) / k; s->kesz = (e[1] + k / 2) / k; s->tap = (e[2] + k / 2) / k; s->ell = (e[3] + k / 2) / k;
}
void m_javit(MENTES *m, int o, int i, int mor, int kesz, int tap, int ell, int tele)
{
    int *a = m->a, *u, k, egyezik; SEREG s;
    m_sereg(m, o, i, &s);
    /* a seregnel tarolt letszam csak kijelzett ertek; csak akkor igazitjuk, ha eddig is egyezett */
    egyezik = a[s.p + 11] == s.letsz[0] && a[s.p + 12] == s.letsz[1] && a[s.p + 13] == s.letsz[2];
    for (k = 0; k < m->NU[o]; k++) {
        u = a + m->U[o] + REK * k;
        if (u[3] != i + 1) continue;
        if (tap >= 0) u[8] = tap;
        if (mor >= 0) { u[10] = mor; if (u[22] < mor) u[22] = mor; }
        if (kesz >= 0) u[11] = kesz;
        if (ell >= 0) u[12] = ell;
        if (tele) { u[13] = u[1] == 3 ? 6 : 500; u[14] = 100; }
    }
    if (egyezik) { m_sereg(m, o, i, &s); for (k = 0; k < 3; k++) a[s.p + 11 + k] = s.letsz[k]; }
}
int m_foglalt(const MENTES *m, int x, int y, int ki)  /* bit0: 1. oldal, bit1: 2. oldal serege all itt */
{
    int o, i, r = 0;
    for (o = 0; o < 2; o++) for (i = 0; i < m->NA[o]; i++) {
        int p = m->A[o] + REK * i;
        if (p != ki && m->a[p + 4] == x && m->a[p + 5] == y) r |= 1 << o;
    }
    return r;
}
int m_mehet(const MENTES *m, int o, int i, int x, int y, const unsigned char *ter, const int (*var)[2])
{
    int k, p = m->A[o] + REK * i;
    if (x < 0 || y < 0 || x >= m->W || y >= m->H) return H_NINCSMEZO;
    if (ter && ter[y * m->W + x] == 5) return H_VIZ;
    if (m_foglalt(m, x, y, p) & (o ? 1 : 2)) return H_ELLENSEG;
    if (var) for (k = 0; k < m->V; k++) if (var[k][0] == x && var[k][1] == y && m->a[m->C + 26 * k] != o + 1) return H_VAROS;
    return H_OK;
}
int m_mozgat(MENTES *m, int o, int i, int x, int y, const unsigned char *ter, const int (*var)[2])
{
    int *a = m->a, p = m->A[o] + REK * i, rx = a[p + 4], ry = a[p + 5], h, c;
    if (a[p + 17] == 1) return H_ORSEG;
    if (ry < 0) return H_HAJON;
    if ((h = m_mehet(m, o, i, x, y, ter, var)) != H_OK) return h;
    a[p + 4] = a[p + 21] = x; a[p + 5] = a[p + 22] = y; a[p + 6] = 0;
    if (!m_foglalt(m, rx, ry, -1)) { c = m->T + 2 * (rx * m->H + ry); a[c] = a[c + 1] = 0; }
    c = m->T + 2 * (x * m->H + y); a[c] = 1; a[c + 1] = o + 1;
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
        if (m_mehet(m, o, i, u, v, ter, var) == H_OK && !m_foglalt(m, u, v, m->A[o] + REK * i)) { *x = u; *y = v; return 1; }
    }
    return 0;
}
