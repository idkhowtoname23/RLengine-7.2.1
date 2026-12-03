# 🚀 RLengine 7.2.1 (`v7.2.1`) — Patch Release Notes

**RLengine 7.2.1** introduces the first generation of the **Modular Sub-Engine System**, enabling pluggable runtime sub-engines to attach cleanly to `Scene` with priority-ordered execution, live Editor toggling, and Lua 5.4 scripting control. (This architecture will be further expanded in **RLengine 8.0**.)

---

## 🌟 What's New in 7.2.1

### 1. 🧩 Modular Sub-Engine System (`Core/SubEngine.hpp`)
* **`ISubEngine` & `SubEngineDescriptor`**: Standardized interface (`GetDescriptor`, `OnAttach`, `OnDetach`, `OnUpdate`, `OnRender`, `OnEditorUI`) with `Name`, `Version`, `Priority`, and `Enabled` state.
* **`SubEngineManager` Integration (`Scene`)**: Priority-sorted registration, live enable/disable toggling, clean detachment (`UnregisterSubEngine` / `ShutdownAll`), and automatic `Scene::Update` / `Scene::Render` dispatch.
* **Built-in `DayNightSubEngine` (`Core/BuiltInSubEngines.hpp`)**: Showcase sub-engine (`"DayNightCycle"`, v7.2.1, disabled by default) animating `WorldEnvironment` sky/ambient and directional sunlight when enabled.

### 2. 📜 Lua 5.4 & Editor Integration
* **`RL.SubEngines` Lua API**: Added `RL.SubEngines.List()`, `RL.SubEngines.SetEnabled(name, enabled)`, and `RL.SubEngines.IsEnabled(name)`.
* **Editor `Stats` Panel**: Added collapsible `Sub-Engines (7.2.1)` section displaying mounted sub-engines, versions, priorities, and live enable checkboxes.

### 3. 🎥 Camera Zoom Fix (Included)
* Expanded Orthographic (`0.0005x..200x`) and Perspective (`0.25..5000.0`) mouse-wheel zoom-out limits and dynamic `FarZ` scaling for large `.glb`/`.gltf` models.

---

## 🛠️ Verification

```powershell
.\RLengine7.2.exe --smoke-test
.\RLengine7.2.exe --smoke-test --dx11
.\RLengine7.2.exe --play --smoke-test 5
```
All suites pass with exit code `0` and `0` code comments across `source/` and `shaders/`.
