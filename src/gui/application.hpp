#pragma once

#include <Windows.h>
#include <d3d11.h>
#include <string>
#include <vector>
#include <shellapi.h>
#include "../core/process.hpp"
#include "../core/injector.hpp"

namespace nexus {

class Application {
public:
    Application();
    ~Application();

    bool initialize(HINSTANCE hInstance);
    void run();
    void shutdown();

private:
    bool createWindow(HINSTANCE hInstance);
    bool createDevice();
    void cleanupDevice();
    void createRenderTarget();
    void cleanupRenderTarget();
    
    void render();
    void renderMainWindow();
    void renderProcessList();
    void renderDllSection();
    void renderLogPanel();
    void renderStatusBar();
    
    void refreshProcessList();
    void handleFileDrop(HDROP hDrop);

    static LRESULT WINAPI wndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

    HWND m_hwnd = nullptr;
    ID3D11Device* m_device = nullptr;
    ID3D11DeviceContext* m_context = nullptr;
    IDXGISwapChain* m_swapChain = nullptr;
    ID3D11RenderTargetView* m_renderTarget = nullptr;

    std::vector<ProcessInfo> m_processes;
    int m_selectedProcess = -1;
    char m_searchFilter[256] = {};
    char m_dllPath[MAX_PATH] = {};
    InjectionMethod m_method = InjectionMethod::LoadLibrary;
    
    bool m_running = true;
    float m_lastRefresh = 0.0f;
    static constexpr float REFRESH_INTERVAL = 2.0f;
};

}
