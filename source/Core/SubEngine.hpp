#pragma once

#include "Core/Types.hpp"
#include "Core/Logger.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace RL
{
    class Scene;

    struct SubEngineDescriptor
    {
        std::string Name = "UnnamedSubEngine";
        std::string Version = "1.0.0";
        i32 Priority = 0;
        bool Enabled = true;
    };

    struct ISubEngine
    {
        virtual ~ISubEngine() = default;
        [[nodiscard]] virtual SubEngineDescriptor GetDescriptor() const = 0;
        virtual bool OnAttach(Scene& scene) = 0;
        virtual void OnDetach(Scene& scene) = 0;
        virtual void OnUpdate(Scene& scene, f32 dt) = 0;
        virtual void OnRender(Scene& scene) {}
        virtual void OnEditorUI(Scene& scene) {}
    };

    struct SubEngineEntry
    {
        SubEngineDescriptor Descriptor;
        std::shared_ptr<ISubEngine> Instance;
        bool Attached = false;
    };

    class SubEngineManager
    {
    public:
        SubEngineManager() = default;
        ~SubEngineManager() = default;

        bool RegisterSubEngine(std::shared_ptr<ISubEngine> subEngine, Scene& scene)
        {
            if (!subEngine)
            {
                return false;
            }

            SubEngineDescriptor desc = subEngine->GetDescriptor();
            for (const auto& entry : m_entries)
            {
                if (entry.Descriptor.Name == desc.Name)
                {
                    RL_LOG_WARN("[SubEngineManager] Sub-engine '{}' is already registered.", desc.Name);
                    return false;
                }
            }

            if (!subEngine->OnAttach(scene))
            {
                RL_LOG_ERROR("[SubEngineManager] Sub-engine '{}' failed OnAttach.", desc.Name);
                return false;
            }

            m_entries.push_back(SubEngineEntry{
                .Descriptor = desc,
                .Instance = std::move(subEngine),
                .Attached = true
            });

            std::stable_sort(m_entries.begin(), m_entries.end(), [](const SubEngineEntry& a, const SubEngineEntry& b) {
                return a.Descriptor.Priority < b.Descriptor.Priority;
            });

            RL_LOG_INFO("[SubEngineManager] Mounted sub-engine '{}' v{} (priority {}, enabled={}).",
                desc.Name, desc.Version, desc.Priority, desc.Enabled);
            return true;
        }

        bool UnregisterSubEngine(std::string_view name, Scene& scene)
        {
            for (auto it = m_entries.begin(); it != m_entries.end(); ++it)
            {
                if (it->Descriptor.Name == name)
                {
                    if (it->Attached && it->Instance)
                    {
                        it->Instance->OnDetach(scene);
                    }
                    RL_LOG_INFO("[SubEngineManager] Unmounted sub-engine '{}'.", it->Descriptor.Name);
                    m_entries.erase(it);
                    return true;
                }
            }
            return false;
        }

        bool SetEnabled(std::string_view name, bool enabled)
        {
            for (auto& entry : m_entries)
            {
                if (entry.Descriptor.Name == name)
                {
                    entry.Descriptor.Enabled = enabled;
                    return true;
                }
            }
            return false;
        }

        [[nodiscard]] bool IsEnabled(std::string_view name) const noexcept
        {
            for (const auto& entry : m_entries)
            {
                if (entry.Descriptor.Name == name)
                {
                    return entry.Descriptor.Enabled;
                }
            }
            return false;
        }

        [[nodiscard]] bool HasSubEngine(std::string_view name) const noexcept
        {
            for (const auto& entry : m_entries)
            {
                if (entry.Descriptor.Name == name)
                {
                    return true;
                }
            }
            return false;
        }

        void UpdateAll(Scene& scene, f32 dt)
        {
            for (auto& entry : m_entries)
            {
                if (entry.Attached && entry.Descriptor.Enabled && entry.Instance)
                {
                    entry.Instance->OnUpdate(scene, dt);
                }
            }
        }

        void RenderAll(Scene& scene)
        {
            for (auto& entry : m_entries)
            {
                if (entry.Attached && entry.Descriptor.Enabled && entry.Instance)
                {
                    entry.Instance->OnRender(scene);
                }
            }
        }

        void RenderEditorUIAll(Scene& scene)
        {
            for (auto& entry : m_entries)
            {
                if (entry.Attached && entry.Descriptor.Enabled && entry.Instance)
                {
                    entry.Instance->OnEditorUI(scene);
                }
            }
        }

        void ShutdownAll(Scene& scene)
        {
            for (auto it = m_entries.rbegin(); it != m_entries.rend(); ++it)
            {
                if (it->Attached && it->Instance)
                {
                    it->Instance->OnDetach(scene);
                    it->Attached = false;
                }
            }
            m_entries.clear();
        }

        [[nodiscard]] std::vector<SubEngineEntry>& GetEntries() noexcept { return m_entries; }
        [[nodiscard]] const std::vector<SubEngineEntry>& GetEntries() const noexcept { return m_entries; }
        [[nodiscard]] usize GetCount() const noexcept { return m_entries.size(); }

        [[nodiscard]] usize GetEnabledCount() const noexcept
        {
            usize count = 0;
            for (const auto& entry : m_entries)
            {
                if (entry.Descriptor.Enabled)
                {
                    ++count;
                }
            }
            return count;
        }

    private:
        std::vector<SubEngineEntry> m_entries;
    };
}
