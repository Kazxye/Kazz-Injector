#include "gui/application.hpp"
#include <Windows.h>

int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    [[maybe_unused]] _In_opt_ HINSTANCE hPrevInstance,
    [[maybe_unused]] _In_ LPSTR lpCmdLine,
    [[maybe_unused]] _In_ int nShowCmd
) {
    nexus::Application app;
    
    if (!app.initialize(hInstance)) {
        MessageBoxW(nullptr, L"Failed to initialize application", L"Error", MB_ICONERROR);
        return 1;
    }

    app.run();
    return 0;
}
