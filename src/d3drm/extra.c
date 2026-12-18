#include <windows.h>
HRESULT WINAPI DllCanUnloadNow(void){return S_FALSE;}
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID p){ if(r==DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(h); return TRUE;}
