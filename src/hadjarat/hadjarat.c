/* Sajat hadjarat osszeallitasa receptbol - Copyright (c) 2026 Szilvasi David, MIT License
   A recept soronkent egy utasitas, a # utani resz megjegyzes; oldal: 1 magyar, 2 osztrak; tab: a tabornok sorszama
     datum EV HONAP HET
     varos SORSZAM OLDAL                  (0-tol, a varnev1.dat sorrendje)
     torol OLDAL TAB
     mozgat OLDAL TAB X Y
     sanc X Y SZINT OLDAL
     uj OLDAL TAB X Y MORAL KESZENLET TAPASZTALAT ELLATMANY / TIPUS NEMZET DARAB LETSZAM / ...              */
#include <stdlib.h>
#include <string.h>
#include "../szerkeszto/mag.h"
#include "hadjarat.h"

static const char *szam_be(const char *p, int *v)
{
    int e = 1, x = 0; while (*p == ' ' || *p == '\t') p++;
    if (*p == '-') { e = -1; p++; }
    if (*p < '0' || *p > '9') return NULL;
    while (*p >= '0' && *p <= '9') { if (x > 1000000) return NULL; x = x * 10 + *p++ - '0'; }
    *v = e * x; return p;
}
static const char *ures(const char *p) { while (*p == ' ' || *p == '\t' || *p == '\r') p++; return p; }
static int vege(const char *p) { p = ures(p); return !*p || *p == '\n' || *p == '#'; }
static const char *szamok(const char *p, int *v, int n) { int i; for (i = 0; i < n; i++) if (!(p = szam_be(p, v + i))) return NULL; return p; }
static int parancs(const char **p, const char *nev) { int l = (int)strlen(nev); if (strncmp(*p, nev, l) || ((*p)[l] != ' ' && (*p)[l] != '\t')) return 0; *p += l; return 1; }
static int tab_foglalt(const MENTES *m, int o, int tab) { SEREG s; int i; for (i = 0; i < m->NA[o]; i++) { m_sereg(m, o, i, &s); if (s.tab == tab) return 1; } return 0; }      /* a varparancsnokok is */
static int sereg_tab(const MENTES *m, int o, int tab) { SEREG s; int i; for (i = 0; i < m->NA[o]; i++) { m_sereg(m, o, i, &s); if (s.tab == tab && !s.or) return i; } return -1; }

static int *vegrehajt(int *a, int *n, const char *p, int *jo, const MENTES *g)       /* egy sor; *jo = 0: hibas; g: a gyari hadjarat, mintanak */
{
    MENTES m; int v[8], i, k, *b, h, db; UJEGYSEG e[16]; int ne = 0;
    *jo = 0; if (m_ertelmez(&m, a, *n) != M_OK || m.jatek != J_1848) return a;
    for (k = 0; k < 2; k++) { m.mint[k] = g->a + g->U[k]; m.mintdb[k] = g->NU[k]; }
    if (parancs(&p, "datum")) {
        if (!(p = szamok(p, v, 3)) || !vege(p) || v[0] < 1848 || v[0] > 1849 || v[1] < 1 || v[1] > 12 || v[2] < 1 || v[2] > 4) return a;
        memcpy(a + m.datum, v, 3 * sizeof(int)); m_lezar(&m); *jo = 1;
    } else if (parancs(&p, "varos")) {
        if (!(p = szamok(p, v, 2)) || !vege(p) || v[0] < 0 || v[0] >= m.V || v[1] < 1 || v[1] > 2) return a;
        k = m.C + m.f->RV * v[0]; a[k] = a[k + 1] = v[1]; m_lezar(&m); *jo = 1;
    } else if (parancs(&p, "sanc")) {
        if (!(p = szamok(p, v, 4)) || !vege(p) || v[0] < 0 || v[0] >= m.W || v[1] < 0 || v[1] >= m.H || v[2] < 0 || v[2] > 2 || v[3] < 1 || v[3] > 2) return a;
        k = m.T + 2 * (v[0] * m.H + v[1]); a[k] = v[2]; a[k + 1] = v[3]; m_lezar(&m); *jo = 1;
    } else if (parancs(&p, "torol")) {
        if (!(p = szamok(p, v, 2)) || !vege(p) || v[0] < 1 || v[0] > 2 || (i = sereg_tab(&m, v[0] - 1, v[1])) < 0) return a;
        if ((b = m_torol(&m, v[0] - 1, i, &h))) { free(a); a = b; *n = h; *jo = 1; }
    } else if (parancs(&p, "mozgat")) {
        if (!(p = szamok(p, v, 4)) || !vege(p) || v[0] < 1 || v[0] > 2 || (i = sereg_tab(&m, v[0] - 1, v[1])) < 0) return a;
        if (m_mozgat(&m, v[0] - 1, i, v[2], v[3], NULL, NULL) == H_OK) { m_lezar(&m); *jo = 1; }
    } else if (parancs(&p, "uj")) {
        if (!(p = szamok(p, v, 8)) || v[0] < 1 || v[0] > 2 || tab_foglalt(&m, v[0] - 1, v[1]) || !m_tiszt(&m, v[0] - 1, v[1])) return a;
        if (m_mehet(&m, v[0] - 1, 0, v[2], v[3], NULL, NULL) != H_OK) return a;
        for (db = 0; *(p = ures(p)) == '/'; ne++) { int q[4]; if (ne == 16 || !(p = szamok(p + 1, q, 4)) || q[2] < 1) return a; e[ne].tipus = q[0]; e[ne].nemzet = q[1]; e[ne].db = q[2]; e[ne].letsz = q[3]; db += q[2]; }
        if (!ne || !vege(p) || db > MAX_SEREGBEN) return a;
        if (!(b = m_bovit(&m, v[0] - 1, -1, v[1], v[2], v[3], e, ne, v + 4, NULL, 0, &h, &k))) return a;
        free(a); a = b; *n = h; if (m_ertelmez(&m, a, h) != M_OK) return a;
        b = a + m.U[v[0] - 1] + m.f->RU * (m.NU[v[0] - 1] - db);         /* a minta nemzete mas is lehetett */
        for (i = 0; i < ne; i++) for (k = 0; k < e[i].db; k++, b += m.f->RU) b[7] = e[i].nemzet;
        m_lezar(&m); *jo = 1;
    }
    return a;
}
int *hadjarat_epit(const int *alap, int n, const char *r, int szam, int *ujhossz, int *sor)
{
    int *a = malloc(n * sizeof(int)), jo; MENTES m, g; const char *p;
    *sor = 0; if (!a) return NULL;
    memcpy(a, alap, n * sizeof(int));
    if (m_ertelmez(&g, (int *)alap, n) != M_OK || m_ertelmez(&m, a, n) != M_OK || m.jatek != J_1848 || szam < 8 || szam > 99) { free(a); return NULL; }
    a[1] = szam; m_lezar(&m);
    for (*sor = 1; ; r++, ++*sor) {
        p = ures(r);
        if (!vege(p)) { a = vegrehajt(a, &n, p, &jo, &g); if (!jo) { free(a); return NULL; } }
        if (!(r = strchr(r, '\n'))) break;
    }
    if (m_ertelmez(&m, a, n) != M_OK) { free(a); return NULL; }
    *ujhossz = n; return a;
}
int hadjarat_varosok(int *v, int n, const char *r)
{
    int q[2]; const char *p; long long s = 0, regi = 0; int i;
    if (n != 75 * 19 + 1) return 0;
    for (i = 0; i < n - 1; i++) regi += v[i];
    for (; r; r = strchr(r, '\n')) { if (*r == '\n') r++; p = ures(r); if (parancs(&p, "varos") && szamok(p, q, 2) && q[0] >= 0 && q[0] < 75) v[q[0] * 19 + 5] = v[q[0] * 19 + 13] = q[1]; }
    for (i = 0; i < n - 1; i++) s += v[i];
    v[n - 1] = (int)((((v[n - 1] + s - regi) % 2000) + 2000) % 2000);
    return 1;
}
