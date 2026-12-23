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
typedef struct { int *a, n, jatek, fajta /*3 Amerika, 2 Magyarorszag*/, W, H, V; int S[2], U[2], NU[2], A[2], NA[2], C, T, datum, kihagy; const FORMA *f; } MENTES;
typedef struct { int p, tab, x, y, or, db, letsz[3], mor, kesz, tap, ell; } SEREG;
enum { M_OK, M_NEM, M_CSATA, M_OSSZEG };
enum { H_OK, H_NINCSMEZO, H_VIZ, H_ELLENSEG, H_VAROS, H_ORSEG, H_HAJON, H_HEGY };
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
