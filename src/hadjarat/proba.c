/* fejlesztoi proba: proba kampany11.dat varos11.dat recept.txt szam kimappa */
#include <stdio.h>
#include <stdlib.h>
#include "hadjarat.h"
static int *be(const char *f, int *n, int sz) { FILE *h = fopen(f, "rb"); char *b; long l; if (!h) exit(2); fseek(h, 0, 2); l = ftell(h); rewind(h); b = calloc(l + 4, 1); fread(b, 1, l, h); fclose(h); *n = l / sz; return (int *)b; }
int main(int c, char **v)
{
    int n, nv, nr, h, s, *a = be(v[1], &n, 4), *w = be(v[2], &nv, 4), *b; char *r = (char *)be(v[3], &nr, 1), u[500]; FILE *f; (void)c;
    if (!(b = hadjarat_epit(a, n, r, atoi(v[4]), &h, &s))) { printf("HIBA a %d. sorban\n", s); return 1; }
    snprintf(u, 500, "%s/kampany1%s.dat", v[5], v[4]); f = fopen(u, "wb"); fwrite(b, 4, h, f); fclose(f);
    if (!hadjarat_varosok(w, nv, r)) return 1;
    snprintf(u, 500, "%s/varos1%s.dat", v[5], v[4]); f = fopen(u, "wb"); fwrite(w, 4, nv, f); fclose(f); puts("kesz"); return 0;
}
