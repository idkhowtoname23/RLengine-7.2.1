# RLengine 7.0 → 7.2.1 — Verified Max-Entity Benchmarks

![RLengine 7.0 to 7.2.1 Max-Entity Benchmark](benchmarks/RLengine_7.0_to_7.2.1_MaxEntities_Benchmark.png)

All measurements were recorded on **NVIDIA GeForce RTX 5060 (7,895 MB VRAM, DirectX 12, 1600x900, VSync OFF)**.

---

## 📊 1,000,000+ Entities Generational Comparison (7.0 vs 7.1 vs 7.2 vs 7.2.1)

| Version | Architecture | 1M Entities FPS | 1M Frame Time | Peak Entity Capacity |
| :--- | :--- | :---: | :---: | :---: |
| **RLengine 7.0** | DX12 + Blender Editor | ~41.5 FPS (38–45) | ~24.1 ms (22.2–26.3) | 1,000,000 |
| **RLengine 7.1** | Dual RHI (DX12 + DX11) + 176B PBR | **51.00 FPS** | **19.58 ms** | 1,000,000+ |
| **RLengine 7.2 (`v7.2.0`)** | HDR PostFX + IK + Capsules + Export | **46.80 FPS** | **21.367 ms** | 1,000,000+ |
| **RLengine 7.2.1 (`v7.2.1`)** | + Modular Sub-Engine System | **42.17 FPS** | **23.715 ms** | 1,000,000+ |

---

## 📈 7.2 vs 7.2.1 Scaling Across Entity Counts

| Active ECS Entities | 7.2 (`v7.2.0`) FPS / Time | 7.2.1 (`v7.2.1`) FPS / Time | Visible (Frustum-Culled) |
| ---: | :---: | :---: | ---: |
| **50,001** | **506.86 FPS** (`1.973 ms`) | **473.59 FPS** (`2.112 ms`) | 1,314 |
| **100,001** | **325.46 FPS** (`3.073 ms`) | **299.92 FPS** (`3.334 ms`) | 1,080 |
| **1,000,001** | **46.80 FPS** (`21.367 ms`) | **42.17 FPS** (`23.715 ms`) | 2,295 |

---

## 🛠️ Reproduce Locally

```powershell
.\build\bin\Release\RLengine7.2.exe --stress-test 50000 --smoke-test 120
.\build\bin\Release\RLengine7.2.exe --stress-test 100000 --smoke-test 120
.\build\bin\Release\RLengine7.2.exe --stress-test 1000000 --smoke-test 30
```
