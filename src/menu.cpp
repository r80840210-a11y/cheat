#include <windows.h>
#include "menu.h"
#include "config.h"

namespace Menu {
static bool gShow = true;
static HWND gHwnd = nullptr;

static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI MenuThread(LPVOID) {
    WNDCLASSEXW wc{ sizeof(wc) };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"RocketMenu";
    RegisterClassExW(&wc);

    // Окно поверх экрана (без рамки)
    gHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        L"RocketMenu", L"ROCKET CS 1.6",
        WS_POPUP,
        50, 50, 300, 400,
        nullptr, nullptr, wc.hInstance, nullptr
    );
    SetLayeredWindowAttributes(gHwnd, 0, 230, LWA_ALPHA);
    ShowWindow(gHwnd, SW_SHOW);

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

void Render() {}
}
