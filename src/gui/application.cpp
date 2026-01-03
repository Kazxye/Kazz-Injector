#include "application.hpp"
#include "theme.hpp"
#include "../utils/logger.hpp"

#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx11.h>
#include <shellapi.h>
#include <commdlg.h>
#include <filesystem>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace nexus {

Application::Application() = default;

Application::~Application() {
    shutdown();
}

bool Application::initialize(HINSTANCE hInstance) {
    if (!createWindow(hInstance)) {
        return false;
    }

    if (!createDevice()) {
        return false;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.IniFilename = nullptr;

    io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\segoeui.ttf", 16.0f);

    theme::apply();

    ImGui_ImplWin32_Init(m_hwnd);
    ImGui_ImplDX11_Init(m_device, m_context);

    refreshProcessList();
    Logger::instance().info("Kazz Injector initialized");

    if (!ProcessManager::isRunningAsAdmin()) {
        Logger::instance().warning("Running without administrator privileges - some processes may be inaccessible");
    }

    return true;
}

bool Application::createWindow(HINSTANCE hInstance) {
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_CLASSDC;
    wc.lpfnWndProc = wndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"KazzInjector";
    RegisterClassExW(&wc);

    m_hwnd = CreateWindowExW(
        WS_EX_ACCEPTFILES,
        wc.lpszClassName,
        L"Kazz Injector",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        900, 650,
        nullptr, nullptr,
        hInstance, this
    );

    if (!m_hwnd) {
        return false;
    }

    ShowWindow(m_hwnd, SW_SHOWDEFAULT);
    UpdateWindow(m_hwnd);
    return true;
}

bool Application::createDevice() {
    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = m_hwnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    constexpr D3D_FEATURE_LEVEL featureLevels[] = {
        D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_0
    };

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
        featureLevels, 2, D3D11_SDK_VERSION,
        &sd, &m_swapChain, &m_device, nullptr, &m_context
    );

    if (FAILED(hr)) {
        return false;
    }

    createRenderTarget();
    return true;
}

void Application::createRenderTarget() {
    ID3D11Texture2D* backBuffer = nullptr;
    m_swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
    m_device->CreateRenderTargetView(backBuffer, nullptr, &m_renderTarget);
    backBuffer->Release();
}

void Application::cleanupRenderTarget() {
    if (m_renderTarget) {
        m_renderTarget->Release();
        m_renderTarget = nullptr;
    }
}

void Application::cleanupDevice() {
    cleanupRenderTarget();
    if (m_swapChain) { m_swapChain->Release(); m_swapChain = nullptr; }
    if (m_context)   { m_context->Release();   m_context = nullptr; }
    if (m_device)    { m_device->Release();    m_device = nullptr; }
}

void Application::shutdown() {
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    cleanupDevice();

    if (m_hwnd) {
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }
}

void Application::run() {
    MSG msg = {};

    while (m_running) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);

            if (msg.message == WM_QUIT) {
                m_running = false;
            }
        }

        if (!m_running) break;

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        render();

        ImGui::Render();

        constexpr float clearColor[] = { 0.08f, 0.08f, 0.10f, 1.0f };
        m_context->OMSetRenderTargets(1, &m_renderTarget, nullptr);
        m_context->ClearRenderTargetView(m_renderTarget, clearColor);

        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        m_swapChain->Present(1, 0);
    }
}

void Application::render() {
    float time = ImGui::GetTime();
    if (time - m_lastRefresh > REFRESH_INTERVAL) {
        refreshProcessList();
        m_lastRefresh = time;
    }

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                            ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("##Main", nullptr, flags);
    renderMainWindow();
    ImGui::End();
}

void Application::renderMainWindow() {
    ImGui::Text("Kazz Injector");
    ImGui::SameLine(ImGui::GetWindowWidth() - 180);

    if (!ProcessManager::isRunningAsAdmin()) {
        ImGui::TextColored(theme::colors::warning(), "[Limited Mode]");
    } else {
        ImGui::TextColored(theme::colors::success(), "[Administrator]");
    }

    ImGui::Separator();
    ImGui::Spacing();

    float panelHeight = ImGui::GetContentRegionAvail().y - 30;

    ImGui::BeginChild("LeftPanel", ImVec2(320, panelHeight), true);
    renderProcessList();
    ImGui::EndChild();

    ImGui::SameLine();

    ImGui::BeginChild("RightPanel", ImVec2(0, panelHeight), false);

    ImGui::BeginChild("DllSection", ImVec2(0, 220), true);
    renderDllSection();
    ImGui::EndChild();

    ImGui::Spacing();

    ImGui::BeginChild("LogSection", ImVec2(0, 0), true);
    renderLogPanel();
    ImGui::EndChild();

    ImGui::EndChild();

    renderStatusBar();
}

void Application::renderProcessList() {
    ImGui::Text("Processes");
    ImGui::SameLine(ImGui::GetContentRegionAvail().x - 60);
    if (ImGui::SmallButton("Refresh")) {
        refreshProcessList();
    }

    ImGui::Separator();
    ImGui::Spacing();

    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##Search", "Search...", m_searchFilter, sizeof(m_searchFilter));
    ImGui::Spacing();

    ImGui::BeginChild("ProcessListScroll", ImVec2(0, 0), false);

    std::string filter(m_searchFilter);
    for (auto& c : filter) c = static_cast<char>(tolower(c));

    for (size_t i = 0; i < m_processes.size(); ++i) {
        const auto& proc = m_processes[i];

        if (!filter.empty()) {
            std::string nameLower = proc.name;
            for (auto& c : nameLower) c = static_cast<char>(tolower(c));
            if (nameLower.find(filter) == std::string::npos) {
                continue;
            }
        }

        char label[256];
        snprintf(label, sizeof(label), "%s##%lu", proc.name.c_str(), proc.pid);

        if (ImGui::Selectable(label, m_selectedProcess == static_cast<int>(i))) {
            m_selectedProcess = static_cast<int>(i);
        }

        if (ImGui::IsItemHovered()) {
            ImGui::BeginTooltip();
            ImGui::Text("PID: %lu", proc.pid);
            ImGui::Text("Arch: %s", proc.is64Bit ? "x64" : "x86");
            if (!proc.path.empty()) {
                ImGui::TextWrapped("Path: %s", proc.path.c_str());
            }
            ImGui::EndTooltip();
        }
    }

    ImGui::EndChild();
}

void Application::renderDllSection() {
    ImGui::Text("Injection Settings");
    ImGui::Separator();
    ImGui::Spacing();

    if (m_selectedProcess >= 0) {
        const auto& proc = m_processes[m_selectedProcess];
        ImGui::TextColored(theme::colors::success(), "Target: %s (PID: %lu) [%s]",
                          proc.name.c_str(), proc.pid, proc.is64Bit ? "x64" : "x86");
    } else {
        ImGui::TextColored(theme::colors::warning(), "No process selected - click a process on the left");
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::Text("DLL Path:");
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 80);
    ImGui::InputText("##DllPath", m_dllPath, sizeof(m_dllPath));
    ImGui::SameLine();

    if (ImGui::Button("Browse", ImVec2(70, 0))) {
        OPENFILENAMEA ofn = {};
        char filename[MAX_PATH] = {};

        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = m_hwnd;
        ofn.lpstrFilter = "DLL Files\0*.dll\0All Files\0*.*\0";
        ofn.lpstrFile = filename;
        ofn.nMaxFile = MAX_PATH;
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;

        if (GetOpenFileNameA(&ofn)) {
            strncpy_s(m_dllPath, filename, MAX_PATH);
        }
    }

    ImGui::TextColored(theme::colors::debug(), "Tip: You can drag & drop DLL files onto this window");

    ImGui::Spacing();

    ImGui::Text("Method:");
    ImGui::SameLine();
    if (ImGui::RadioButton("LoadLibrary", m_method == InjectionMethod::LoadLibrary)) {
        m_method = InjectionMethod::LoadLibrary;
    }
    ImGui::SameLine();
    if (ImGui::RadioButton("Manual Map", m_method == InjectionMethod::ManualMap)) {
        m_method = InjectionMethod::ManualMap;
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    bool canInject = m_selectedProcess >= 0 && strlen(m_dllPath) > 0;

    if (!canInject) {
        ImGui::BeginDisabled();
    }

    if (ImGui::Button("INJECT DLL", ImVec2(ImGui::GetContentRegionAvail().x, 35))) {
        const auto& proc = m_processes[m_selectedProcess];
        auto result = Injector::inject(proc.pid, m_dllPath, m_method);

        if (!result.success) {
            Logger::instance().error("Injection failed: " + result.message);
        }
    }

    if (!canInject) {
        ImGui::EndDisabled();
    }
}

void Application::renderLogPanel() {
    ImGui::Text("Log");
    ImGui::SameLine(ImGui::GetContentRegionAvail().x - 40);
    if (ImGui::SmallButton("Clear")) {
        Logger::instance().clear();
    }
    ImGui::Separator();

    ImGui::BeginChild("LogScroll", ImVec2(0, 0), false);

    const auto& entries = Logger::instance().entries();
    for (const auto& entry : entries) {
        ImVec4 color;
        switch (entry.level) {
            case LogLevel::Debug:   color = theme::colors::debug();   break;
            case LogLevel::Info:    color = theme::colors::info();    break;
            case LogLevel::Warning: color = theme::colors::warning(); break;
            case LogLevel::Error:   color = theme::colors::error();   break;
            case LogLevel::Success: color = theme::colors::success(); break;
        }

        ImGui::TextColored(theme::colors::debug(), "[%s]",
                          Logger::formatTimestamp(entry.timestamp).c_str());
        ImGui::SameLine();
        ImGui::TextColored(color, "[%s]", Logger::levelToString(entry.level));
        ImGui::SameLine();
        ImGui::TextWrapped("%s", entry.message.c_str());
    }

    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 10) {
        ImGui::SetScrollHereY(1.0f);
    }

    ImGui::EndChild();
}

void Application::renderStatusBar() {
    ImGui::Separator();
    ImGui::Text("Processes: %zu", m_processes.size());
    ImGui::SameLine(ImGui::GetWindowWidth() - 200);
    ImGui::TextColored(theme::colors::debug(), "github.com/Kazxye");
}

void Application::refreshProcessList() {
    m_processes = ProcessManager::enumerate();

    if (m_selectedProcess >= static_cast<int>(m_processes.size())) {
        m_selectedProcess = -1;
    }
}

void Application::handleFileDrop(HDROP hDrop) {
    wchar_t path[MAX_PATH];
    if (DragQueryFileW(hDrop, 0, path, MAX_PATH)) {
        WideCharToMultiByte(CP_UTF8, 0, path, -1, m_dllPath, MAX_PATH, nullptr, nullptr);
        Logger::instance().info("Loaded DLL: " + std::string(m_dllPath));
    }
    DragFinish(hDrop);
}

LRESULT WINAPI Application::wndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam)) {
        return true;
    }

    Application* app = nullptr;

    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCT*>(lParam);
        app = static_cast<Application*>(cs->lpCreateParams);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(app));
    } else {
        app = reinterpret_cast<Application*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    }

    switch (msg) {
        case WM_SIZE:
            if (app && app->m_device && wParam != SIZE_MINIMIZED) {
                app->cleanupRenderTarget();
                app->m_swapChain->ResizeBuffers(0, LOWORD(lParam), HIWORD(lParam),
                                                DXGI_FORMAT_UNKNOWN, 0);
                app->createRenderTarget();
            }
            return 0;

        case WM_DROPFILES:
            if (app) {
                app->handleFileDrop(reinterpret_cast<HDROP>(wParam));
            }
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

}