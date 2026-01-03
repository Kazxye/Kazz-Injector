#pragma once

#include <imgui.h>

namespace nexus::theme {

inline void apply() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    style.WindowRounding = 6.0f;
    style.FrameRounding = 4.0f;
    style.GrabRounding = 4.0f;
    style.PopupRounding = 4.0f;
    style.ScrollbarRounding = 4.0f;
    style.TabRounding = 4.0f;
    
    style.WindowPadding = ImVec2(12, 12);
    style.FramePadding = ImVec2(8, 4);
    style.ItemSpacing = ImVec2(8, 6);
    style.ItemInnerSpacing = ImVec2(6, 4);
    style.ScrollbarSize = 14.0f;
    style.GrabMinSize = 12.0f;

    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 0.0f;
    style.PopupBorderSize = 1.0f;

    constexpr auto rgb = [](int r, int g, int b, float a = 1.0f) {
        return ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, a);
    };

    colors[ImGuiCol_WindowBg]             = rgb(22, 22, 26);
    colors[ImGuiCol_ChildBg]              = rgb(28, 28, 32);
    colors[ImGuiCol_PopupBg]              = rgb(28, 28, 32, 0.98f);
    colors[ImGuiCol_Border]               = rgb(45, 45, 52);
    colors[ImGuiCol_BorderShadow]         = rgb(0, 0, 0, 0);

    colors[ImGuiCol_FrameBg]              = rgb(35, 35, 42);
    colors[ImGuiCol_FrameBgHovered]       = rgb(45, 45, 55);
    colors[ImGuiCol_FrameBgActive]        = rgb(55, 55, 65);

    colors[ImGuiCol_TitleBg]              = rgb(18, 18, 22);
    colors[ImGuiCol_TitleBgActive]        = rgb(22, 22, 28);
    colors[ImGuiCol_TitleBgCollapsed]     = rgb(18, 18, 22, 0.75f);

    colors[ImGuiCol_MenuBarBg]            = rgb(25, 25, 30);
    colors[ImGuiCol_ScrollbarBg]          = rgb(22, 22, 26);
    colors[ImGuiCol_ScrollbarGrab]        = rgb(50, 50, 58);
    colors[ImGuiCol_ScrollbarGrabHovered] = rgb(65, 65, 75);
    colors[ImGuiCol_ScrollbarGrabActive]  = rgb(80, 80, 90);

    colors[ImGuiCol_CheckMark]            = rgb(110, 170, 255);
    colors[ImGuiCol_SliderGrab]           = rgb(90, 140, 220);
    colors[ImGuiCol_SliderGrabActive]     = rgb(110, 160, 240);

    colors[ImGuiCol_Button]               = rgb(55, 90, 150);
    colors[ImGuiCol_ButtonHovered]        = rgb(65, 105, 175);
    colors[ImGuiCol_ButtonActive]         = rgb(75, 120, 195);

    colors[ImGuiCol_Header]               = rgb(45, 75, 130);
    colors[ImGuiCol_HeaderHovered]        = rgb(55, 90, 150);
    colors[ImGuiCol_HeaderActive]         = rgb(65, 105, 170);

    colors[ImGuiCol_Separator]            = rgb(45, 45, 52);
    colors[ImGuiCol_SeparatorHovered]     = rgb(70, 110, 180);
    colors[ImGuiCol_SeparatorActive]      = rgb(90, 130, 200);

    colors[ImGuiCol_ResizeGrip]           = rgb(55, 90, 150, 0.25f);
    colors[ImGuiCol_ResizeGripHovered]    = rgb(70, 110, 180, 0.65f);
    colors[ImGuiCol_ResizeGripActive]     = rgb(90, 130, 200, 0.90f);

    colors[ImGuiCol_Tab]                  = rgb(35, 60, 105);
    colors[ImGuiCol_TabHovered]           = rgb(55, 90, 150);
    colors[ImGuiCol_TabActive]            = rgb(50, 85, 145);
    colors[ImGuiCol_TabUnfocused]         = rgb(28, 45, 80);
    colors[ImGuiCol_TabUnfocusedActive]   = rgb(38, 65, 115);

    colors[ImGuiCol_TableHeaderBg]        = rgb(30, 30, 36);
    colors[ImGuiCol_TableBorderStrong]    = rgb(45, 45, 52);
    colors[ImGuiCol_TableBorderLight]     = rgb(38, 38, 44);
    colors[ImGuiCol_TableRowBg]           = rgb(0, 0, 0, 0);
    colors[ImGuiCol_TableRowBgAlt]        = rgb(255, 255, 255, 0.02f);

    colors[ImGuiCol_TextSelectedBg]       = rgb(55, 90, 150, 0.45f);
    colors[ImGuiCol_DragDropTarget]       = rgb(110, 170, 255, 0.90f);
    colors[ImGuiCol_NavHighlight]         = rgb(110, 170, 255);

    colors[ImGuiCol_Text]                 = rgb(230, 230, 235);
    colors[ImGuiCol_TextDisabled]         = rgb(110, 110, 120);
}

namespace colors {
    inline ImVec4 success() { return ImVec4(0.35f, 0.78f, 0.45f, 1.0f); }
    inline ImVec4 error()   { return ImVec4(0.92f, 0.38f, 0.38f, 1.0f); }
    inline ImVec4 warning() { return ImVec4(0.95f, 0.75f, 0.30f, 1.0f); }
    inline ImVec4 info()    { return ImVec4(0.45f, 0.68f, 0.95f, 1.0f); }
    inline ImVec4 debug()   { return ImVec4(0.65f, 0.65f, 0.70f, 1.0f); }
}

}
