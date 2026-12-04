# 🚀 RLengine 7.2.1 (`v7.2.1`) — Patch Release Notes

**RLengine 7.2.1** introduces the first generation of the **Modular Sub-Engine System**, enabling pluggable runtime sub-engines to attach cleanly to `Scene` with priority-ordered execution, live Editor toggling and parameter UI, and Lua 5.4 scripting control. (This architecture will be further expanded in **RLengine 8.0**.)

---

## 🌟 What's New in 7.2.1

### 1. 🧩 Modular Sub-Engine System (`Core/SubEngine.hpp`)
* **`ISubEngine` & `SubEngineDescriptor`**: Standardized interface (`GetDescriptor`, `OnAttach`, `OnDetach`, `OnUpdate`, `OnRender`, `OnEditorUI`) with `Name`, `Version`, `Priority`, and `Enabled` state.
* **`SubEngineManager` Integration (`Scene`)**: Priority-sorted registration, live enable/disable toggling, clean detachment (`UnregisterSubEngine` / `ShutdownAll`), and automatic `Scene::Update` / `Scene::Render` / `OnEditorUI` dispatch.

### 2. 🛠️ 5 Built-In Toggleable Sub-Engines (`Core/BuiltInSubEngines.hpp`)
All built-in sub-engines are mounted via `RegisterBuiltInSubEngines(scene)` (disabled by default so existing scenes remain untouched until enabled):
1. **`DayNightCycle`** *(priority 10)*: Animates `WorldEnvironment` sky/ambient color and directional sunlight rotation/intensity with live `Time of Day` and `Cycle Speed` sliders.
2. **`WindField`** *(priority 20)*: Applies sinusoidal 3D wind gusts and turbulence to dynamic `RigidBodyComponent` entities with `Wind Strength` and `Gust Frequency` controls.
3. **`AutoLODDistance`** *(priority 30)*: Automatically toggles `MeshComponent::IsVisible` based on squared distance from the active `Camera` (`Max View Dist` slider + live culled mesh counter).
4. **`TurntableShowcase`** *(priority 40)*: Smoothly rotates non-static `MeshComponent` entities around Y for 3D model inspection (`Spin Speed` slider).
5. **`WatchdogTelemetry`** *(priority 50)*: Tracks peak frame `dt`, frame spike count (`Spike Threshold`), peak entity count, and process RAM in real time.

### 3. 📜 Lua 5.4 & Editor Integration
* **`RL.SubEngines` Lua API**: Added `RL.SubEngines.List()`, `RL.SubEngines.SetEnabled(name, enabled)`, and `RL.SubEngines.IsEnabled(name)`.
* **Editor `Stats` Panel**: Added collapsible `Sub-Engines (7.2.1)` section displaying mounted sub-engines, versions, priorities, live enable checkboxes, and per-sub-engine `OnEditorUI` parameter controls.

### 4. 🎥 Camera Zoom & Benchmark Chart (Included)
* Expanded Orthographic (`0.0005x..200x`) and Perspective (`0.25..5000.0`) mouse-wheel zoom-out limits and dynamic `FarZ` scaling for large `.glb`/`.gltf` models.
* Added live-measured generational benchmarks (`7.0` vs `7.1` vs `7.2` vs `7.2.1`) in [BENCHMARKS.md](BENCHMARKS.md).

---

## 🛠️ Verification

```powershell
.\RLengine7.2.exe --smoke-test
.\RLengine7.2.exe --smoke-test --dx11
.\RLengine7.2.exe --play --smoke-test 5
```
All suites pass with exit code `0` and `0` code comments across `source/` and `shaders/`.
