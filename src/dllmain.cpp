#include <windows.h>
#include "menu.h"
#include "hooks.h"

BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hMod);
        CreateThread(nullptr, 0, [](LPVOID) -> DWORD {
            InitHooks();
            Menu::Init();
            return 0;
        }, nullptr, 0, nullptr);
    }
    return TRUE;
}
