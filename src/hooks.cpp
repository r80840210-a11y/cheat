#include <windows.h>
#include <string>
#include "hooks.h"
#include "config.h"
#include "MinHook.h"

static uintptr_t B = 0;
using Redraw_t = int(__stdcall*)(float, int);
static Redraw_t oR1 = nullptr, oR2 = nullptr, oR3 = nullptr;

static int __stdcall hR1(float t, int i) { return oR1 ? oR1(t, i) : 0; }
static int __stdcall hR2(float t, int i) { return oR2 ? oR2(t, i) : 0; }
static int __stdcall hR3(float t, int i) { return oR3 ? oR3(t, i) : 0; }

static void TryHook(uintptr_t rva, void* hook, void** orig, const char* name) {
    void* addr = (void*)(B + rva);
    if (MH_CreateHook(addr, hook, orig) == MH_OK) {
        MH_EnableHook(addr);
        OutputDebugStringA((std::string("[ROCKET] hooked ") + name + "\n").c_str());
    }
}

void InitHooks() {
    B = (uintptr_t)GetModuleHandleA("hw.dll");
    if (!B) return;
    MH_Initialize();
    TryHook(0x00005DE0, (void*)&hR1, (void**)&oR1, "HUD_Redraw #1");
    TryHook(0x00034620, (void*)&hR2, (void**)&oR2, "HUD_Redraw #2");
    TryHook(0x000AFF40, (void*)&hR3, (void**)&oR3, "HUD_Redraw #3");
}
