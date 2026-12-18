#include <windows.h>
#include <d3d9.h>
#include "imgui.h"
#include "imgui_impl_dx9.h"
#include "imgui_impl_win32.h"
#include "menu.h"
#include "config.h"

namespace Menu {
static bool gShow = true;
static IDirect3DDevice9* gDev = nullptr;

// Сохраняем оригинальный Present
typedef HRESULT(WINAPI* Present_t)(IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*);
static Present_t oPresent = nullptr;

static HRESULT WINAPI HP(IDirect3DDevice9* d, const RECT* s, const RECT* sr, HWND w, const RGNDATA* rd) {
    if (!gDev) {
        gDev = d;
        ImGui::CreateContext();
        ImGui_ImplWin32_Init(GetForegroundWindow());
        ImGui_ImplDX9_Init(d);
    }

    ImGui_ImplDX9_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("ROCKET CS 1.6", &gShow);
    if (ImGui::BeginTabBar("t")) {
        if (ImGui::BeginTabItem("AIM")) {
            ImGui::Checkbox("Aimbot", &gCfg.aimEnable);
            ImGui::SliderFloat("FOV", &gCfg.aimFov, 10.f, 360.f);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("VISUALS")) {
            ImGui::Checkbox("ESP", &gCfg.esp);
            ImGui::Checkbox("Chams", &gCfg.chams);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("PLAYER")) {
            ImGui::Checkbox("Bhop", &gCfg.bhop);
            ImGui::Checkbox("No Recoil", &gCfg.noRecoil);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::End();

    ImGui::EndFrame();
    ImGui::Render();
    ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());

    return oPresent ? oPresent(d, s, sr, w, rd) : S_OK;
}

void Render() {}

void Init() {
    WNDCLASSEXW wc{ sizeof(wc) };
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"rc";
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, L"rc", L"", WS_OVERLAPPEDWINDOW, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);

    IDirect3D9* d3d = Direct3DCreate9(D3D_SDK_VERSION);
    D3DPRESENT_PARAMETERS pp{};
    pp.Windowed = TRUE;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    pp.BackBufferFormat = D3DFMT_UNKNOWN;

    IDirect3DDevice9* dev = nullptr;
    d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hwnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &dev);

    void** vt = *(void***)dev;
    oPresent = (Present_t)vt[17];

    DWORD old;
    VirtualProtect(&vt[17], sizeof(void*), PAGE_EXECUTE_READWRITE, &old);
    vt[17] = &HP;
    VirtualProtect(&vt[17], sizeof(void*), old, &old);

    dev->Release();
    d3d->Release();
    DestroyWindow(hwnd);
}
}
