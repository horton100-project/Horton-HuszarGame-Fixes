/* Megoszthato hadjaratfajl - Copyright (c) 2026 Szilvasi David, MIT License
   "HORTON-HADJARAT1", a maradek ujjlenyomata, majd: alap szama, a menukep szama, az eredmeny hossza (szamokban) es ujjlenyomata,
   kezdet es veg (3-3 szam), a harom szoveg (hossz + UTF-16), az elteres hossza es szamai.
   Az elteres: { atveendo szamok hossza, helye az alapban, uj szamok hossza, uj szamok } ismetlodve. */
#include <stdlib.h>
#include <string.h>
#include "../szerkeszto/mag.h"
#include "csomag.h"
#define FEJ 16
#define MAXN 200000
const unsigned GYARI[7] = { 0x353BB05Bu, 0x4636295Eu, 0x467686EFu, 0x7E2BBFFBu, 0xD8253D98u, 0x4636295Eu, 0x39C970FDu };

unsigned ujjlenyomat(const void *p, size_t n) { const unsigned char *b = p; unsigned h = 2166136261u; while (n--) h = (h ^ *b++) * 16777619u; return h; }
static unsigned kulcs(const int *p) { return ujjlenyomat(p, 6 * sizeof(int)); }
static int elteres(const int *a, int na, const int *b, int nb, int *d)        /* d: legalabb 4 * nb + 8 hely */
{
    int *t = malloc(65536 * sizeof(int)), *lanc = malloc((na + 1) * sizeof(int)), i, j, k, n = 0, fej = 0, uj = 0, hely, leg, l, pr;
    if (!t || !lanc) { free(t); free(lanc); return -1; }
    memset(t, -1, 65536 * sizeof(int));
    for (i = na - 6; i >= 0; i--) { k = kulcs(a + i) & 65535; lanc[i] = t[k]; t[k] = i; }
    d[0] = d[1] = 0; n = 3; hely = 0;
    for (j = 0; j < nb; ) {
        leg = 0; k = hely + uj;                     /* eloszor ugyanott folytatva */
        for (l = 0; k + l < na && j + l < nb && a[k + l] == b[j + l]; l++) ;
        if (l >= 4) leg = l;
        if (leg < 40 && j + 6 <= nb) for (i = t[kulcs(b + j) & 65535], pr = 0; i >= 0 && pr < 64; i = lanc[i], pr++) { for (l = 0; i + l < na && j + l < nb && a[i + l] == b[j + l]; l++) ; if (l >= 6 && l > leg) { leg = l; k = i; } }
        if (!leg) { d[n++] = b[j++]; uj++; continue; }
        d[fej + 2] = uj; fej = n; d[n] = leg; d[n + 1] = k; n += 3; uj = 0; hely = k + leg; j += leg;
    }
    d[fej + 2] = uj; free(t); free(lanc); return n;
}
static int alkalmaz(const int *a, int na, const int *d, int nd, int *ki, int nb)
{
    int i = 0, n = 0;
    while (i < nd) {
        int c, h, u; if (nd - i < 3) return 0;
        c = d[i]; h = d[i + 1]; u = d[i + 2]; i += 3;
        if (c < 0 || h < 0 || u < 0 || c > na || h > na - c || c > nb - n) return 0;
        memcpy(ki + n, a + h, c * sizeof(int)); n += c;
        if (u > nd - i || u > nb - n) return 0;
        memcpy(ki + n, d + i, u * sizeof(int)); n += u; i += u;
    }
    return n == nb;
}
static int hosszu(const unsigned short *s, int max) { int i; for (i = 0; i < max - 1 && s[i]; i++) ; return i; }
static int datum_jo(const int *k, const int *v)
{
    int i; const int *d = k;
    for (i = 0; i < 2; i++, d = v) if (d[0] < 1848 || d[0] > 1850 || (d[0] == 1850 && d[1] > 1) || d[1] < 1 || d[1] > 12 || d[2] < 1 || d[2] > 4) return 0;
    if (k[0] > 1849 || (v[0] * 12 + v[1]) * 4 + v[2] <= (k[0] * 12 + k[1]) * 4 + k[2]) return 0;
    return 1;
}
static unsigned char *be4(unsigned char *p, int v) { memcpy(p, &v, 4); return p + 4; }
static int ki4(const unsigned char **p, const unsigned char *v, int *x) { if (v - *p < 4) return 0; memcpy(x, *p, 4); *p += 4; return 1; }

unsigned char *csomag_ir(const HADJ *h, const int *a, int na, const int *b, int nb, size_t *hossz)
{
    int *c = malloc(nb * sizeof(int)), *d = malloc((4 * (size_t)nb + 8) * sizeof(int)), nd, i, l; unsigned char *k = NULL, *p; MENTES m; const unsigned short *s;
    if (c && d) {
        memcpy(c, b, nb * sizeof(int)); c[1] = 8;                    /* a sorszam gepenkent mas */
        if (m_ertelmez(&m, (int *)b, nb) == M_OK) { m.a = c; m_lezar(&m); }
        nd = elteres(a, na, c, nb, d);
        if (nd > 0 && (k = malloc(FEJ + 200 + (80 + 1800) * 2 + nd * sizeof(int))) != NULL) {
            memcpy(k, "HORTON-HADJARAT1", FEJ); p = k + FEJ + 4;
            p = be4(p, h->alap); p = be4(p, h->kep); p = be4(p, nb); p = be4(p, (int)ujjlenyomat(c, nb * sizeof(int)));
            for (i = 0; i < 3; i++) p = be4(p, h->kezd[i]);
            for (i = 0; i < 3; i++) p = be4(p, h->vege[i]);
            for (i = 0; i < 3; i++) { s = i ? h->le[i - 1] : h->nev; l = hosszu(s, i ? 900 : 80); p = be4(p, l); memcpy(p, s, l * 2); p += l * 2; }
            p = be4(p, nd); memcpy(p, d, nd * sizeof(int)); p += nd * sizeof(int);
            *hossz = p - k; be4(k + FEJ, (int)ujjlenyomat(k + FEJ + 4, *hossz - FEJ - 4));
        }
    }
    free(c); free(d); return k;
}
static int fej(const unsigned char *p, size_t n, HADJ *h, int *nb, int *fnv, const unsigned char **d, int *nd)
{
    const unsigned char *v = p + n; int i, l, f;
    memset(h, 0, sizeof *h);
    if (n < FEJ + 60 || n > 4u << 20 || memcmp(p, "HORTON-HADJARAT1", FEJ)) return CS_NEM;
    memcpy(&f, p + FEJ, 4); p += FEJ + 4; if ((unsigned)f != ujjlenyomat(p, v - p)) return CS_NEM;
    if (!ki4(&p, v, &h->alap) || !ki4(&p, v, &h->kep) || !ki4(&p, v, nb) || !ki4(&p, v, fnv)) return CS_NEM;
    for (i = 0; i < 6; i++) if (!ki4(&p, v, i < 3 ? &h->kezd[i] : &h->vege[i - 3])) return CS_NEM;
    for (i = 0; i < 3; i++) {
        unsigned short *s = i ? h->le[i - 1] : h->nev; int k;
        if (!ki4(&p, v, &l) || l < 0 || l >= (i ? 900 : 80) || v - p < l * 2) return CS_NEM;
        memcpy(s, p, l * 2); p += l * 2; for (k = 0; k < l; k++) if (s[k] < 32) s[k] = ' ';
    }
    if (!ki4(&p, v, nd) || *nd < 0 || (size_t)(v - p) != *nd * sizeof(int)) return CS_NEM;
    if (h->alap < 10 || h->alap > 16 || h->kep < 0 || h->kep > 6 || *nb < 100 || *nb > MAXN || !h->nev[0] || !datum_jo(h->kezd, h->vege)) return CS_NEM;
    *d = p; return CS_OK;
}
int csomag_fej(const unsigned char *p, size_t n, HADJ *h) { int nb, f, nd; const unsigned char *d; return fej(p, n, h, &nb, &f, &d, &nd); }
int csomag_olvas(const unsigned char *p, size_t n, const int *a, int na, int szam, int **ki, int *nki)
{
    HADJ h; int nb, f, nd, e, *d, *b; const unsigned char *q; MENTES m;
    if ((e = fej(p, n, &h, &nb, &f, &q, &nd)) != CS_OK) return e;
    if (ujjlenyomat(a, na * sizeof(int)) != GYARI[h.alap - 10]) return CS_ALAP;
    d = malloc(nd * sizeof(int) + 4); b = malloc(nb * sizeof(int)); e = CS_NEM;
    if (d && b) { memcpy(d, q, nd * sizeof(int)); if (alkalmaz(a, na, d, nd, b, nb) && ujjlenyomat(b, nb * sizeof(int)) == (unsigned)f) e = CS_HIBA; }
    if (e == CS_HIBA && m_ertelmez(&m, b, nb) == M_OK && hadjarat_ep(b, nb)) { b[1] = szam; memcpy(b + m.datum, h.kezd, sizeof h.kezd); m_lezar(&m); *ki = b; *nki = nb; b = NULL; e = CS_OK; }
    free(d); free(b); return e;
}
int hadjarat_ep(const int *a, int n)
{
    MENTES m; SEREG s; int o, i, k; char volt[2][600];
    if (m_ertelmez(&m, (int *)a, n) != M_OK || m.jatek != J_1848) return 0;
    memset(volt, 0, sizeof volt);
    for (o = 0; o < 2; o++) {
        if (m.NA[o] < 1 || m.NA[o] > 250 || m.NU[o] > 800) return 0;
        for (i = 0; i < m.NA[o]; i++) {
            m_sereg(&m, o, i, &s);
            if (s.tab < 1 || s.tab >= 600 || !m_tiszt(&m, o, s.tab) || volt[o][s.tab]) return 0;          /* egy tabornok csak egy sereget vezethet: kulonben a jatek leall */
            volt[o][s.tab] = 1; if (s.x < 0 || s.x >= m.W || s.y < 0 || s.y >= m.H) return 0;
        }
    }
    for (k = 0; k < m.V; k++) if (m_gazda(&m, k) < 1 || m_gazda(&m, k) > 2) return 0;
    return 1;
}
