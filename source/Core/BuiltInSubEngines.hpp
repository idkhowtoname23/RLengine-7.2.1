#pragma once

#include "Core/SubEngine.hpp"
#include "Scene/Scene.hpp"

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
            m_timeOfDay = std::fmod(m_timeOfDay + dt * 0.05f, 1.0f);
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

    private:
        f32 m_timeOfDay = 0.25f;
    };
}
