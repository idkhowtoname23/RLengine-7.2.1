#pragma once

#include "Core/Types.hpp"
#include <string>
#include <imgui.h>

namespace RL
{
    struct GameHUDState
    {
        bool enabled = true;
        int score = 0;
        int highScore = 0;
        int lives = 3;
        float distance = 0.0f;
        float speed = 0.0f;
        int gameState = 0;
        std::string message = "";
    };

    class GameHUD
    {
    public:
        static GameHUDState& GetState() noexcept
        {
            static GameHUDState s_state;
            return s_state;
        }

        static void SetEnabled(bool enabled) noexcept
        {
            GetState().enabled = enabled;
        }

        static bool IsEnabled() noexcept
        {
            return GetState().enabled;
        }

        static void Render()
        {
            auto& state = GetState();
            if (!state.enabled) return;

            const ImGuiIO& io = ImGui::GetIO();
            const ImGuiWindowFlags hudFlags = ImGuiWindowFlags_NoDecoration |
                                              ImGuiWindowFlags_AlwaysAutoResize |
                                              ImGuiWindowFlags_NoSavedSettings |
                                              ImGuiWindowFlags_NoFocusOnAppearing |
                                              ImGuiWindowFlags_NoNav |
                                              ImGuiWindowFlags_NoMove;

            ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, 25.0f), ImGuiCond_Always, ImVec2(0.5f, 0.0f));
            ImGui::SetNextWindowBgAlpha(0.85f);

            ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.0f);
            ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.9f, 1.0f, 0.85f));
            ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.04f, 0.06f, 0.12f, 0.90f));

            if (ImGui::Begin("##CyberRunnerHUD", nullptr, hudFlags))
            {
                ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.85f, 1.0f), " CYBER RUNNER 3D [RLengine 7.2.1] ");
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(0.4f, 0.5f, 0.6f, 1.0f), "|");
                ImGui::SameLine();

                ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.1f, 1.0f), " SCORE: %05d ", state.score);
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(0.4f, 0.5f, 0.6f, 1.0f), "|");
                ImGui::SameLine();

                ImGui::TextColored(ImVec4(0.2f, 0.9f, 1.0f, 1.0f), " DIST: %.0f m ", state.distance);
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(0.4f, 0.5f, 0.6f, 1.0f), "|");
                ImGui::SameLine();

                ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.8f, 1.0f), " SPEED: %.1f ", state.speed);
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(0.4f, 0.5f, 0.6f, 1.0f), "|");
                ImGui::SameLine();

                ImGui::TextColored(ImVec4(1.0f, 0.25f, 0.35f, 1.0f), " LIVES: ");
                ImGui::SameLine();
                for (int i = 0; i < 3; ++i)
                {
                    if (i < state.lives)
                    {
                        ImGui::TextColored(ImVec4(1.0f, 0.15f, 0.3f, 1.0f), "[x] ");
                    }
                    else
                    {
                        ImGui::TextColored(ImVec4(0.4f, 0.4f, 0.4f, 0.5f), "[ ] ");
                    }
                    ImGui::SameLine();
                }
            }
            ImGui::End();
            ImGui::PopStyleColor(2);
            ImGui::PopStyleVar(2);

            if (state.gameState == 0)
            {
                ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
                ImGui::SetNextWindowBgAlpha(0.92f);
                ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 12.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.0f);
                ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.2f, 1.0f, 0.5f, 0.9f));
                ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.04f, 0.06f, 0.10f, 0.95f));

                if (ImGui::Begin("##StartOverlay", nullptr, hudFlags))
                {
                    ImGui::Spacing();
                    ImGui::TextColored(ImVec4(0.2f, 1.0f, 0.6f, 1.0f), "  === CYBER RUNNER 3D ===  ");
                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Spacing();
                    ImGui::Text("  [A] / [D] or Left/Right  : Switch 3 Lanes");
                    ImGui::Text("  [Space] or [W] / Up      : Jump");
                    ImGui::Text("  [T]                      : Toggle DayNightCycle");
                    ImGui::Spacing();
                    ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "  * Dodge Red Barrier Cubes");
                    ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.1f, 1.0f), "  * Collect Golden Energy Orbs (+100)");
                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Spacing();
                    ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.2f, 1.0f), "     >> Press [ SPACE ] to Start! <<");
                    ImGui::Spacing();
                }
                ImGui::End();
                ImGui::PopStyleColor(2);
                ImGui::PopStyleVar(2);
            }
            else if (state.gameState == 2)
            {
                ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
                ImGui::SetNextWindowBgAlpha(0.95f);
                ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 12.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 3.0f);
                ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 0.2f, 0.2f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.12f, 0.02f, 0.04f, 0.97f));

                if (ImGui::Begin("##GameOverOverlay", nullptr, hudFlags))
                {
                    ImGui::Spacing();
                    ImGui::TextColored(ImVec4(1.0f, 0.15f, 0.25f, 1.0f), "      !!! GAME OVER !!!      ");
                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Spacing();
                    ImGui::Text(" Final Score:   %d", state.score);
                    ImGui::Text(" Best Highscore: %d", state.highScore);
                    ImGui::Text(" Total Distance: %.0f meters", state.distance);
                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Spacing();
                    ImGui::TextColored(ImVec4(1.0f, 0.9f, 0.2f, 1.0f), "  >> Press [ R ] or [ SPACE ] to Restart <<");
                    ImGui::Spacing();
                }
                ImGui::End();
                ImGui::PopStyleColor(2);
                ImGui::PopStyleVar(2);
            }
        }
    };
}
