#include <windows.h>
#include "menu.h"
#include "config.h"

namespace Menu {
static HWND gHwnd = nullptr;

static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_DESTROY) { PostQuitMessage(0); return 0; }
    if (m == WM_COMMAND) {
        int id = LOWORD(w);
        if (id == 1) { gCfg.aimEnable = !gCfg.aimEnable; MessageBoxA(h, gCfg.aimEnable ? "Aim ON" : "Aim OFF", "ROCKET", MB_OK); }
        if (id == 2) { gCfg.esp = !gCfg.esp; MessageBoxA(h, gCfg.esp ? "ESP ON" : "ESP OFF", "ROCKET", MB_OK); }
        if (id == 3) { gCfg.bhop = !gCfg.bhop; MessageBoxA(h, gCfg.bhop ? "Bhop ON" : "Bhop OFF", "ROCKET", MB_OK); }
        if (id == 4) { gCfg.noRecoil = !gCfg.noRecoil; MessageBoxA(h, gCfg.noRecoil ? "NoRecoil ON" : "NoRecoil OFF", "ROCKET", MB_OK); }
    }
    if (m == WM_KEYDOWN && w == VK_INSERT) {
        ShowWindow(gHwnd, IsWindowVisible(gHwnd) ? SW_HIDE : SW_SHOW);
    }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI MenuThread(LPVOID) {
    WNDCLASSEXW wc{ sizeof(wc) };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"RocketMenu";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassExW(&wc);

    gHwnd = CreateWindowExW(
        WS_EX_TOPMOST,
        L"RocketMenu", L"ROCKET CS 1.6",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
        40, 40, 260, 240,
        nullptr, nullptr, wc.hInstance, nullptr
    );

    CreateWindowW(L"BUTTON", L"Aimbot",     WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 20, 20,  200, 30, gHwnd, (HMENU)1, wc.hInstance, nullptr);
    CreateWindowW(L"BUTTON", L"ESP / WH",   WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 20, 60,  200, 30, gHwnd, (HMENU)2, wc.hInstance, nullptr);
    CreateWindowW(L"BUTTON", L"Bhop",       WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 20, 100, 200, 30, gHwnd, (HMENU)3, wc.hInstance, nullptr);
    CreateWindowW(L"BUTTON", L"No Recoil",  WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 20, 140, 200, 30, gHwnd, (HMENU)4, wc.hInstance, nullptr);

    ShowWindow(gHwnd, SW_SHOW);
    UpdateWindow(gHwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}

void Init() {
    CreateThread(nullptr, 0, MenuThread, nullptr, 0, nullptr);
}
}
