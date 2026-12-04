#pragma once

#include "Core/SubEngine.hpp"
#include "Core/Memory/MemoryStats.hpp"
#include "Scene/Scene.hpp"

#include <imgui.h>
#include <algorithm>
#include <cmath>

namespace RL
{
    class DayNightSubEngine final : public ISubEngine
    {
    public:
        [[nodiscard]] SubEngineDescriptor GetDescriptor() const override
        {
            return SubEngineDescriptor{
                .Name = "DayNightCycle",
                .Version = "7.2.1",
                .Priority = 10,
                .Enabled = false
            };
        }

        bool OnAttach(Scene& scene) override
        {
            m_timeOfDay = 0.25f;
            (void)scene;
            return true;
        }

        void OnDetach(Scene& scene) override
        {
            (void)scene;
        }

        void OnUpdate(Scene& scene, f32 dt) override
        {
            m_timeOfDay = std::fmod(m_timeOfDay + dt * m_cycleSpeed, 1.0f);
            const f32 angle = m_timeOfDay * 6.2831853f;
            const f32 sunElev = std::sin(angle);
            const f32 dayFactor = std::clamp(sunElev * 0.5f + 0.5f, 0.05f, 1.0f);

            auto& env = scene.GetEnvironment();
            env.SkyColor.x = 0.02f + 0.14f * dayFactor;
            env.SkyColor.y = 0.03f + 0.22f * dayFactor;
            env.SkyColor.z = 0.06f + 0.34f * dayFactor;
            env.AmbientStrength = 0.45f + 0.75f * dayFactor;

            for (Entity e : scene.GetAliveEntities())
            {
                if (auto* lc = scene.TryGetComponent<LightComponent>(e); lc && lc->Type == LightType::Directional)
                {
                    if (auto* tr = scene.TryGetComponent<TransformComponent>(e))
                    {
                        tr->Rotation.x = 0.35f + 1.15f * dayFactor;
                    }
                    lc->Intensity = 0.4f + 2.2f * dayFactor;
                    break;
                }
            }
        }

        void OnEditorUI(Scene& scene) override
        {
            (void)scene;
            ImGui::SliderFloat("Time of Day", &m_timeOfDay, 0.0f, 1.0f);
            ImGui::SliderFloat("Cycle Speed", &m_cycleSpeed, 0.01f, 0.5f);
        }

    private:
        f32 m_timeOfDay = 0.25f;
        f32 m_cycleSpeed = 0.05f;
    };

    class WindFieldSubEngine final : public ISubEngine
    {
    public:
        [[nodiscard]] SubEngineDescriptor GetDescriptor() const override
        {
            return SubEngineDescriptor{
                .Name = "WindField",
                .Version = "7.2.1",
                .Priority = 20,
                .Enabled = false
            };
        }

        bool OnAttach(Scene& scene) override
        {
            m_elapsed = 0.0f;
            (void)scene;
            return true;
        }

        void OnDetach(Scene& scene) override
        {
            (void)scene;
        }

        void OnUpdate(Scene& scene, f32 dt) override
        {
            m_elapsed += dt;
            const f32 gust = 0.5f + 0.5f * std::sin(m_elapsed * m_gustFrequency);
            const f32 forceX = m_windStrength * gust;
            const f32 forceZ = m_windStrength * 0.35f * std::cos(m_elapsed * m_gustFrequency * 0.7f);

            for (Entity e : scene.GetAliveEntities())
            {
                auto* rb = scene.TryGetComponent<RigidBodyComponent>(e);
                if (!rb || rb->Type != BodyType::Dynamic)
                {
                    continue;
                }
                const f32 invMass = 1.0f / (std::max)(0.1f, rb->Mass);
                rb->LinearVelocity.x += forceX * invMass * dt;
                rb->LinearVelocity.z += forceZ * invMass * dt;
            }
        }

        void OnEditorUI(Scene& scene) override
        {
            (void)scene;
            ImGui::SliderFloat("Wind Strength", &m_windStrength, 0.0f, 30.0f);
            ImGui::SliderFloat("Gust Frequency", &m_gustFrequency, 0.2f, 6.0f);
        }

    private:
        f32 m_elapsed = 0.0f;
        f32 m_windStrength = 6.5f;
        f32 m_gustFrequency = 1.5f;
    };

    class AutoLODDistanceSubEngine final : public ISubEngine
    {
    public:
        [[nodiscard]] SubEngineDescriptor GetDescriptor() const override
        {
            return SubEngineDescriptor{
                .Name = "AutoLODDistance",
                .Version = "7.2.1",
                .Priority = 30,
                .Enabled = false
            };
        }

        bool OnAttach(Scene& scene) override
        {
            m_culledCount = 0;
            (void)scene;
            return true;
        }

        void OnDetach(Scene& scene) override
        {
            for (Entity e : scene.GetAliveEntities())
            {
                if (auto* mc = scene.TryGetComponent<MeshComponent>(e))
                {
                    mc->IsVisible = true;
                }
            }
        }

        void OnUpdate(Scene& scene, f32 dt) override
        {
            (void)dt;
            const auto& camPos = scene.GetCamera().GetPosition();
            const f32 maxDistSq = m_maxRenderDistance * m_maxRenderDistance;
            u32 culled = 0;

            for (Entity e : scene.GetAliveEntities())
            {
                auto* mc = scene.TryGetComponent<MeshComponent>(e);
                const auto* tr = scene.TryGetComponent<TransformComponent>(e);
                if (!mc || !tr)
                {
                    continue;
                }
                const f32 dx = tr->Position.x - camPos.x;
                const f32 dy = tr->Position.y - camPos.y;
                const f32 dz = tr->Position.z - camPos.z;
                const f32 distSq = dx * dx + dy * dy + dz * dz;
                const bool visible = distSq <= maxDistSq;
                mc->IsVisible = visible;
                if (!visible)
                {
                    ++culled;
                }
            }
            m_culledCount = culled;
        }

        void OnEditorUI(Scene& scene) override
        {
            (void)scene;
            ImGui::SliderFloat("Max View Dist", &m_maxRenderDistance, 10.0f, 1000.0f);
            ImGui::Text("Distance-culled meshes: %u", m_culledCount);
        }

        [[nodiscard]] u32 GetCulledCount() const noexcept { return m_culledCount; }
        void SetMaxRenderDistance(f32 dist) noexcept { m_maxRenderDistance = dist; }

    private:
        f32 m_maxRenderDistance = 120.0f;
        u32 m_culledCount = 0;
    };

    class TurntableShowcaseSubEngine final : public ISubEngine
    {
    public:
        [[nodiscard]] SubEngineDescriptor GetDescriptor() const override
        {
            return SubEngineDescriptor{
                .Name = "TurntableShowcase",
                .Version = "7.2.1",
                .Priority = 40,
                .Enabled = false
            };
        }

        bool OnAttach(Scene& scene) override
        {
            (void)scene;
            return true;
        }

        void OnDetach(Scene& scene) override
        {
            (void)scene;
        }

        void OnUpdate(Scene& scene, f32 dt) override
        {
            for (Entity e : scene.GetAliveEntities())
            {
                if (!scene.HasComponent<MeshComponent>(e))
                {
                    continue;
                }
                if (const auto* rb = scene.TryGetComponent<RigidBodyComponent>(e); rb && rb->Type == BodyType::Static)
                {
                    continue;
                }
                if (auto* tr = scene.TryGetComponent<TransformComponent>(e))
                {
                    tr->Rotation.y += m_spinSpeed * dt;
                }
            }
        }

        void OnEditorUI(Scene& scene) override
        {
            (void)scene;
            ImGui::SliderFloat("Spin Speed (rad/s)", &m_spinSpeed, -3.0f, 3.0f);
        }

    private:
        f32 m_spinSpeed = 0.65f;
    };

    class WatchdogTelemetrySubEngine final : public ISubEngine
    {
    public:
        [[nodiscard]] SubEngineDescriptor GetDescriptor() const override
        {
            return SubEngineDescriptor{
                .Name = "WatchdogTelemetry",
                .Version = "7.2.1",
                .Priority = 50,
                .Enabled = false
            };
        }

        bool OnAttach(Scene& scene) override
        {
            m_peakFrameMs = 0.0f;
            m_spikeCount = 0;
            m_peakEntities = 0;
            (void)scene;
            return true;
        }

        void OnDetach(Scene& scene) override
        {
            (void)scene;
        }

        void OnUpdate(Scene& scene, f32 dt) override
        {
            const f32 ms = dt * 1000.0f;
            if (ms > m_peakFrameMs)
            {
                m_peakFrameMs = ms;
            }
            if (ms > m_spikeThresholdMs)
            {
                ++m_spikeCount;
            }
            const usize entCount = scene.GetAliveEntityCount();
            if (entCount > m_peakEntities)
            {
                m_peakEntities = entCount;
            }
        }

        void OnEditorUI(Scene& scene) override
        {
            (void)scene;
            const auto proc = Memory::MemoryStats::GetProcessMemory();
            ImGui::SliderFloat("Spike Threshold (ms)", &m_spikeThresholdMs, 8.0f, 100.0f);
            ImGui::Text("Peak dt: %.2f ms | Spikes: %u | Peak Ents: %zu | RAM: %.1f MB",
                m_peakFrameMs, m_spikeCount, m_peakEntities, proc.workingSetBytes / (1024.0 * 1024.0));
        }

        [[nodiscard]] f32 GetPeakFrameMs() const noexcept { return m_peakFrameMs; }
        [[nodiscard]] u32 GetSpikeCount() const noexcept { return m_spikeCount; }

    private:
        f32 m_spikeThresholdMs = 33.3f;
        f32 m_peakFrameMs = 0.0f;
        u32 m_spikeCount = 0;
        usize m_peakEntities = 0;
    };

    inline void RegisterBuiltInSubEngines(Scene& scene)
    {
        auto& mgr = scene.GetSubEngineManager();
        mgr.RegisterSubEngine(std::make_shared<DayNightSubEngine>(), scene);
        mgr.RegisterSubEngine(std::make_shared<WindFieldSubEngine>(), scene);
        mgr.RegisterSubEngine(std::make_shared<AutoLODDistanceSubEngine>(), scene);
        mgr.RegisterSubEngine(std::make_shared<TurntableShowcaseSubEngine>(), scene);
        mgr.RegisterSubEngine(std::make_shared<WatchdogTelemetrySubEngine>(), scene);
    }
}
