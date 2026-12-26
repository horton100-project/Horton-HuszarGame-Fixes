/* Sajat hadjarat osszeallitasa az 1848-hoz a jatek gyari hadjaratabol es egy rovid receptbol
   Copyright (c) 2026 Szilvasi David, MIT License */
#ifndef HADJARAT_H
#define HADJARAT_H
/* alap: a gyari kampany1N.dat szamai; recept: szoveg; szam: az uj hadjarat sorszama (8 vagy tobb).
   Siker: uj, felszabaditando tomb, kulonben NULL, es *sor a hibas sor szama */
int *hadjarat_epit(const int *alap, int n, const char *recept, int szam, int *ujhossz, int *sor);
/* varos1N.dat: a varosok kezdeti gazdaja; helyben modositja */
int hadjarat_varosok(int *v, int n, const char *recept);
#endif
