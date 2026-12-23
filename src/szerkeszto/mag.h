/* Pro Libertate mentesek ertelmezese es modositasa - Copyright (c) 2026 Szilvasi David, MIT License */
#ifndef MAG_H
#define MAG_H
#define REK 49                       /* egy egyseg / egy sereg rekordja: 49 egesz */
typedef struct { int *a, n, fajta /*3 Amerika, 2 Magyarorszag*/, W, H, V; int S[2], U[2], NU[2], A[2], NA[2], C, T, datum; } MENTES;
typedef struct { int p, tab, x, y, or, db, letsz[3], mor, kesz, tap, ell; } SEREG;
enum { M_OK, M_NEM, M_CSATA, M_OSSZEG };
enum { H_OK, H_NINCSMEZO, H_VIZ, H_ELLENSEG, H_VAROS, H_ORSEG, H_HAJON };
int  m_ertelmez(MENTES *m, int *a, int n);           /* a tombot nem masolja */
int  m_osszeg(const MENTES *m);
void m_lezar(MENTES *m);                              /* ellenorzo osszeg */
void m_sereg(const MENTES *m, int o, int i, SEREG *s);
void m_javit(MENTES *m, int o, int i, int mor, int kesz, int tap, int ell, int tele);   /* -1: marad */
int  m_mehet(const MENTES *m, int o, int i, int x, int y, const unsigned char *ter, const int (*var)[2]);
int  m_mozgat(MENTES *m, int o, int i, int x, int y, const unsigned char *ter, const int (*var)[2]);
int  m_foglalt(const MENTES *m, int x, int y, int kiveve);
int  m_melle(const MENTES *m, int o, int i, int vx, int vy, const unsigned char *ter, const int (*var)[2], int *x, int *y);
int  m_szomszed(int x1, int y1, int x2, int y2);
#endif
