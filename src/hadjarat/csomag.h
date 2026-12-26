/* Megoszthato hadjaratfajl (.hadjarat) az 1848-hoz: csak a gyari hadjarattol valo elteres van benne.
   Copyright (c) 2026 Szilvasi David, MIT License */
#ifndef CSOMAG_H
#define CSOMAG_H
#include <stddef.h>
typedef struct { unsigned short nev[80], le[2][900]; int kezd[3], vege[3], alap, kep; } HADJ;   /* UTF-16 szovegek; alap: a gyari hadjarat szama, 10-16; kep: a menukep, 0-6 */
enum { CS_OK, CS_NEM /* nem ilyen fajl vagy serult */, CS_ALAP /* az eredeti gyari hadjarat kell hozza */, CS_HIBA };
unsigned ujjlenyomat(const void *p, size_t n);
extern const unsigned GYARI[7];                       /* a kampany10-16.dat ujjlenyomata */
/* a[] a gyari hadjarat, b[] a sajat (m_ertelmez altal elfogadott); uj, felszabaditando tomb */
unsigned char *csomag_ir(const HADJ *h, const int *a, int na, const int *b, int nb, size_t *hossz);
int csomag_fej(const unsigned char *p, size_t n, HADJ *h);                        /* csak a leiras */
int csomag_olvas(const unsigned char *p, size_t n, const int *a, int na, int szam, int **ki, int *nki);
int hadjarat_ep(const int *a, int n);                 /* a jatek be tudja-e tolteni: 1 igen */
#endif
