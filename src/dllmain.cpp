#include <windows.h>
#include "menu.h"

BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hMod);
        Menu::Init();
    }
    return TRUE;
}
