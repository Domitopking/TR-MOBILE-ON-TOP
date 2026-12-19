#pragma once
// Icono flotante del modo Panel: reemplaza la barra plegada ("Gatyo |
// Minecraft...") que habria quedado al cerrar el menu. Es solo la imagen del
// tiburon (PNG con transparencia, sin placa de fondo), se arrastra a cualquier
// punto de la pantalla (la posicion se guarda en la config) y al tocarlo
// despliega el menu, como antes hacia la barra.
//
// Como la burbuja del ClickGUI, se asigna g_window: la vista tactil de Java
// (getWindowRect) queda del tamaño del icono para que lleguen los toques.
#include <cstdint>
#include "Images/panel_icon_gatyo.h"

static GLint g_panelIconTex = 0;
static bool g_panelIconDragged = false;

static float PanelIconSize() {
        return 64.0f * scaleGlobal * uiScale;
}

static ImVec2 PanelIconPos() {
        float size = PanelIconSize();
        ImVec2 pos(panelIconX < 0.0f ? screenWidth * 0.05f : panelIconX,
                   panelIconY < 0.0f ? screenHeight * 0.42f : panelIconY);
        pos.x = ImClamp(pos.x, 0.0f, screenWidth - size);
        pos.y = ImClamp(pos.y, 0.0f, screenHeight - size);
        return pos;
}

static void DrawPanelFloatingIcon() {
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) g_panelIconDragged = false;
        if (!g_panelIconTex) g_panelIconTex = CreateTextureFromMemoryPNG(kPanelIconPng, (int)sizeof(kPanelIconPng));
        float size = PanelIconSize();
        ImVec2 pos = PanelIconPos();
        ImGuiIO& io = ImGui::GetIO();

        ImGui::SetNextWindowPos(pos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(size, size), ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings |
                                 ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove |
                                 ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
        if (ImGui::Begin("##panel_icon", NULL, flags)) {
                g_window = ImGui::GetCurrentWindow();  // zona tactil para Java
                ImDrawList* dl = ImGui::GetWindowDrawList();
                ImGui::SetCursorScreenPos(pos);
                ImGui::InvisibleButton("##panel_icon_hit", ImVec2(size, size));
                bool held = ImGui::IsItemActive();
                if (held && !ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                        if (ImGui::IsMouseDragging(ImGuiMouseButton_Left, 14.0f * scaleGlobal)) g_panelIconDragged = true;
                        if (g_panelIconDragged) {
                                panelIconX = pos.x + io.MouseDelta.x;
                                panelIconY = pos.y + io.MouseDelta.y;
                        }
                }
                if (ImGui::IsItemDeactivated() && !g_panelIconDragged) {
                        // tocarlo despliega el panel: se pide como si fuera la
                        // barra. La ventana plegada se coloca detras del icono
                        // para que la animacion de apertura salga de el.
                        ImGuiWindow* w = ImGui::FindWindowByName("###GatyoMain");
                        if (w && w->Collapsed) {
                                float barH = w->TitleBarRect().GetHeight();
                                ImGui::SetWindowPos("###GatyoMain",
                                        ImVec2(pos.x + size * 0.5f - w->Size.x * 0.5f, pos.y + size - barH));
                                w->WantCollapseToggle = true;
                        }
                }
                if (g_panelIconTex) {
                        // solo la imagen, con su tamaño y orientacion originales
                        dl->AddImage((ImTextureID)(intptr_t)g_panelIconTex, pos, ImVec2(pos.x + size, pos.y + size));
                } else {
                        // si la textura no se pudo crear: un circulo con la marca
                        // para que el menu siga pudiendo abrirse
                        GatyoPalette p = GatyoGetPalette();
                        ImVec2 c(pos.x + size * 0.5f, pos.y + size * 0.5f);
                        dl->AddCircleFilled(c, size * 0.5f, GatyoU32(GatyoAlpha(p.bg, 0.9f)), 24);
                        dl->AddCircle(c, size * 0.5f, GatyoU32(GatyoAlpha(p.border, 0.9f)), 24,
                                      ImMax(2.0f, 2.0f * scaleGlobal));
                        float glyph = size * 0.55f;
                        GatyoFlowText(dl, ImVec2(c.x - glyph * 0.3f, c.y - glyph * 0.5f), "g", glyph, 1.0f, false);
                }
        }
        ImGui::End();
        ImGui::PopStyleVar();
}
