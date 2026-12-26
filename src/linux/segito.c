/* Az eredeti (Clickteam-fele) jatektelepitok vegigvitele felugyelet nelkul Wine alatt.
   Copyright (c) 2026 Szilvasi David, MIT License
   segito.exe "telepito.exe"   0: kesz, 2: nem indult el, 3: hibauzenet vagy ismeretlen ablak, 4: idotullepes */
#include <windows.h>
#include <stdio.h>
#include <string.h>
static HWND tovabb, kilepes, igen, ok, pipa; static int van, halad; static DWORD proc; static char hiba[600];
static BOOL CALLBACK gyerek(HWND h, LPARAM l)
{
    char o[40], s[200], t[200], *p, *q; (void)l;
    if (!IsWindowVisible(h)) return TRUE;
    GetClassNameA(h, o, 40); s[0] = 0; SendMessageTimeoutA(h, WM_GETTEXT, 200, (LPARAM)s, SMTO_ABORTIFHUNG, 1000, NULL);
    for (p = s, q = t; *p; p++) if (*p != '&') *q++ = *p;
    *q = 0;
    if (lstrcmpiA(o, "Button")) { if (!lstrcmpiA(o, "Static") && lstrlenA(hiba) < 300) { lstrcatA(hiba, t); lstrcatA(hiba, " | "); } return TRUE; }
    if (!strncmp(t, "Ind", 3) || !strncmp(t, "Run", 3) || !strncmp(t, "Launch", 6)) { pipa = h; return TRUE; }
    if (!IsWindowEnabled(h)) return TRUE;
    if (!strncmp(t, "Tov", 3) || !strncmp(t, "Next", 4)) tovabb = h;
    else if (!strncmp(t, "Kil", 3) || !strncmp(t, "Exit", 4)) kilepes = h;
    else if (!strncmp(t, "Igen", 4) || !strncmp(t, "Yes", 3)) igen = h;
    else if (!strncmp(t, "OK", 2)) ok = h;
    else if (!strncmp(t, "M", 1) || !strncmp(t, "Cancel", 6)) halad = 1;       /* Megsem: masol */
    return TRUE;
}
static BOOL CALLBACK ablak(HWND h, LPARAM l)
{
    DWORD p; (void)l; GetWindowThreadProcessId(h, &p);
    if (p == proc && IsWindowVisible(h) && IsWindowEnabled(h))       /* egy uzenetablak mogotti ablak tiltott */ { van = 1; EnumChildWindows(h, gyerek, 0); }
    return TRUE;
}
int main(int c, char **v)
{
    STARTUPINFOA s = { sizeof s }; PROCESS_INFORMATION p; char pr[2000]; DWORD kezd = GetTickCount(), utolso = kezd; int lepes = 0, var = 0, kesz = 0, masolt = 0; DWORD igenkor = 0; HWND elozo = NULL; char elozos[600] = "", b[40]; DWORD mikor = 0;
    if (c < 2) return 2;
    snprintf(pr, sizeof pr, "\"%s\"", v[1]);
    if (!CreateProcessA(NULL, pr, NULL, NULL, FALSE, 0, NULL, NULL, &s, &p)) { printf("nem indul: %lu\n", GetLastError()); return 2; }
    proc = p.dwProcessId;
    for (;;) {
        HWND g = NULL;
        if (WaitForSingleObject(p.hProcess, 700) == WAIT_OBJECT_0) { printf("vege, %d lepes\n", lepes); return kesz ? 0 : 3; }
        tovabb = kilepes = igen = ok = pipa = NULL; van = halad = 0; hiba[0] = 0; EnumWindows(ablak, 0);
        if (igen) g = igen;                       /* a celmappa letrehozasa */
        else if (ok && !tovabb) { printf("uzenet: %s\n", hiba); TerminateProcess(p.hProcess, 3); return 3; }
        else if (halad) { utolso = GetTickCount(); masolt = 1; }
        else if (igenkor && !masolt && GetTickCount() - igenkor < 20000) ;        /* az Igen utan magatol indul a masolas: egy ujabb Tovabb felbeszakitana */
        else if (tovabb) g = tovabb;
        else if (kilepes && !pipa && !strstr(hiba, "siker") && !strstr(hiba, "success") && ++var < 40) ;       /* a masolas elott is van egy pillanat, amikor csak a Kilepes el */
        else if (kilepes) { if (pipa) SendMessageTimeoutA(pipa, BM_SETCHECK, BST_UNCHECKED, 0, SMTO_ABORTIFHUNG, 1000, NULL); g = kilepes; }
        if (g && g == elozo && !strcmp(hiba, elozos) && GetTickCount() - mikor < 8000) continue;      /* ugyanezen az oldalon mar kattintottunk */
        if (g || halad) var = 0;
        if (g) {
            if (g == kilepes && g != igen) kesz = masolt && (pipa || strstr(hiba, "siker") || strstr(hiba, "success") || !tovabb);
            if (g == igen) igenkor = GetTickCount();
            GetWindowTextA(g, b, 40); printf("%s -> %s\n", hiba, b); elozo = g; lstrcpynA(elozos, hiba, sizeof elozos); mikor = GetTickCount(); PostMessageA(g, BM_CLICK, 0, 0); lepes++; utolso = GetTickCount(); Sleep(600); }
        if (lepes > 40) { printf("korbe jar: %s\n", hiba); TerminateProcess(p.hProcess, 3); return 3; }
        if (GetTickCount() - utolso > 120000 || GetTickCount() - kezd > 1500000) { printf("idotullepes: %s\n", hiba); TerminateProcess(p.hProcess, 4); return 4; }
    }
}
