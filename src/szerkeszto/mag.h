/* Huszar Games mentesek ertelmezese es modositasa (Pro Libertate, Hunyadi hadai, 1848)
   Copyright (c) 2026 Szilvasi David, MIT License */
#ifndef MAG_H
#define MAG_H
enum { J_PL = 0, J_HUN = 1, J_1848 = 2 };
typedef struct {
    int jatek, RU, RA, RG, oldalhossz;             /* egyseg-, sereg-, tabornokrekord es oldalfejlec hossza */
    int u_osztaly, u_sereg, u_tap, u_mor, u_kesz, u_ell, u_letsz, u_szaz, u_mormax;
    int a_tab, a_x, a_y, a_x2, a_y2, a_or, a_osszeg;  /* -1: nincs ilyen mezo */
    int RV;                                       /* egy varos rekordja; elso mezoje a gazda (1, 2) */
} FORMA;
typedef struct { int *a, n, jatek, fajta /*3 Amerika, 2 Magyarorszag*/, W, H, V; int S[2], U[2], NU[2], A[2], NA[2], C, T, datum, kihagy; const FORMA *f;
    const int *mint[2]; int mintdb[2]; /* mintaegysegek a jatek tobbi hadjaratabol (RU egesz darabonkent), az olvaso tolti ki */ } MENTES;
typedef struct { int p, tab, x, y, or, db, letsz[3], mor, kesz, tap, ell; } SEREG;
enum { M_OK, M_NEM, M_CSATA, M_OSSZEG };
enum { H_OK, H_NINCSMEZO, H_VIZ, H_ELLENSEG, H_VAROS, H_ORSEG, H_HAJON, H_HEGY };
/* uj egysegek: tipus (1-16), nemzet, darab, letszam egysegenkent */
typedef struct { int tipus, nemzet, db, letsz; } UJEGYSEG;
typedef struct { int tipus, oldal, nemzet, kesobb; } EZRED;        /* az ezrednevek katalogusa; tipus 0: nem adhato uj egysegnek */
enum { U_OK, U_NINCSMINTA, U_SOKSEREG, U_SOKEGYSEG, U_HIBA };
#define MAX_SEREG 240                /* a jatekok tombje oldalankent 250 sereget es 800 egyseget fogad be */
#define MAX_EGYSEG 780
#define MAX_SEREGBEN 40
/* uj, felszabaditando tomb: az o oldal i. seregehez (i < 0: uj sereg a tab tabornokkal az x;y mezon) egysegeket ad */
int *m_bovit(const MENTES *m, int o, int i, int tab, int x, int y, const UJEGYSEG *e, int n, const int ert[4] /* moral, keszenlet, tapasztalat, ellatmany */, const EZRED *kat, int katdb, int *ujhossz, int *hiba);
int *m_torol(const MENTES *m, int o, int i, int *ujhossz);
/* az i. sereg egysegeit lecsereli: ki[k] != 0 a kihagyando egyseg (k: az oldal egysegeinek sorszama), rek az oldal
   osszes egysegrekordja atirva; tab: az uj tabornok, vagy a regi */
int *m_atir(const MENTES *m, int o, int i, int tab, const int *rek, const char *ki, int *ujhossz);
int  m_teljes(const MENTES *m, int o, int tipus);      /* a tipus teljes letszama az oldal egysegei alapjan; 0: nincs ilyen egyseg */
int *m_tiszt(const MENTES *m, int o, int tab);         /* a tabornok sajat rekordja (elso szam: 1 elerheto), vagy NULL */
int  m_ertelmez(MENTES *m, int *a, int n);           /* a tombot nem masolja; barmelyik jatek mentese */
int  m_osszeg(const MENTES *m);
void m_lezar(MENTES *m);                              /* ellenorzo osszeg */
void m_sereg(const MENTES *m, int o, int i, SEREG *s);
void m_javit(MENTES *m, int o, int i, int mor, int kesz, int tap, int ell, int tele);   /* -1: marad */
int  m_mehet(const MENTES *m, int o, int i, int x, int y, const unsigned char *ter, const int (*var)[2]);
int  m_mozgat(MENTES *m, int o, int i, int x, int y, const unsigned char *ter, const int (*var)[2]);
int  m_kotott(const MENTES *m, int o, int i, const unsigned char *ter);
int  m_gazda(const MENTES *m, int varos);               /* a varos gazdaja: 1 vagy 2 (mas is lehet) */
int  m_foglalt(const MENTES *m, int x, int y, int kiveve);
int  m_melle(const MENTES *m, int o, int i, int vx, int vy, const unsigned char *ter, const int (*var)[2], int *x, int *y);
int  m_szomszed(int x1, int y1, int x2, int y2);
#endif
