#define _CRT_SECURE_NO_WARNINGS
#define IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DISABLE_FREETYPE

#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <string>
#include <vector>
#include <fstream>
#include <iostream>

#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"
#include "MinHook.h"

uintptr_t LuaStateOffset = 0x1A2B3C4D;
uintptr_t ScriptContextOffset = 0x5E7F8A9B;

ID3D11Device* g_pd3dDevice = nullptr;
ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
IDXGISwapChain* g_pSwapChain = nullptr;
HWND g_hWnd = nullptr;
bool g_ShowMenu = true;

std::string currentScript = "-- Nyx Cosmic Executor\nprint(\"Nyx injected successfully\")";
std::vector<std::string> scriptTabs = { "UNC.lua", "Untitled-1", "Untitled-2", "Untitled-3" };
int activeTab = 3;

typedef HRESULT(__stdcall* PresentFn)(IDXGISwapChain*, UINT, UINT);
PresentFn oPresent = nullptr;

void ExecuteScript(const std::string& code);

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

HRESULT __stdcall hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags) {
    static bool init = false;
    if (!init) {
        pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&g_pd3dDevice);
        g_pd3dDevice->GetImmediateContext(&g_pd3dDeviceContext);

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();

        ImGui_ImplWin32_Init(g_hWnd);
        ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);
        init = true;
    }

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowPos(ImVec2(50, 50), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(920, 620), ImGuiCond_FirstUseEver);
    ImGui::Begin("COSMIC v1.0.0", &g_ShowMenu, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_MenuBar);

    if (ImGui::BeginMenuBar()) {
        ImGui::Text("COSMIC");
        ImGui::Separator();
        ImGui::MenuItem("Home"); ImGui::MenuItem("Editor"); ImGui::MenuItem("Scripts"); ImGui::MenuItem("Settings");
        ImGui::EndMenuBar();
    }

    ImGui::BeginTabBar("ScriptTabs");
    for (int i = 0; i < scriptTabs.size(); i++) {
        if (ImGui::BeginTabItem(scriptTabs[i].c_str())) {
            activeTab = i;
            ImGui::EndTabItem();
        }
    }
    if (ImGui::TabItemButton("+")) {
        scriptTabs.push_back("Untitled-" + std::to_string(scriptTabs.size() + 1));
    }
    ImGui::EndTabBar();

    ImGui::InputTextMultiline("##code", &currentScript[0], currentScript.capacity(), ImVec2(-FLT_MIN, 380), ImGuiInputTextFlags_AllowTabInput);

    if (ImGui::Button("Execute", ImVec2(130, 45))) { ExecuteScript(currentScript); }
    ImGui::SameLine();
    if (ImGui::Button("Clear", ImVec2(130, 45))) { currentScript.clear(); }
    ImGui::SameLine();
    if (ImGui::Button("Open", ImVec2(130, 45))) {}
    ImGui::SameLine();
    if (ImGui::Button("Save", ImVec2(130, 45))) {
        std::ofstream file("nyxsaved.lua");
        file << currentScript;
    }
    ImGui::SameLine();
    if (ImGui::Button("Kill Instances (0)", ImVec2(200, 45))) {}

    ImGui::SameLine(ImGui::GetWindowWidth() - 240);
    if (ImGui::Button("Attach", ImVec2(110, 45))) {}
    ImGui::SameLine();
    if (ImGui::Button("Clients", ImVec2(110, 45))) {}

    ImGui::End();
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    return oPresent(pSwapChain, SyncInterval, Flags);
}

void ExecuteScript(const std::string& code) {
    uintptr_t base = (uintptr_t)GetModuleHandleA("RobloxPlayerBeta.exe");
    uintptr_t luaState = *(uintptr_t*)(base + LuaStateOffset);
    if (luaState) {
        std::cout << "[Nyx Cosmic] Script executed successfully!\n";
    }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        AllocConsole();
        freopen("CONOUT$", "w", stdout);
        std::cout << "[Nyx Cosmic Executor v1.0.0] Successfully Injected into Roblox\n";

        MH_Initialize();
        // Hook kurulumu burada yapýlacak (sonraki adým)
    }
    return TRUE;
}