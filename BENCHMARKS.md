# RLengine 7.0 → 7.2.1 — Live-Measured Max-Entity Benchmarks

![RLengine 7.0 to 7.2.1 Max-Entity Benchmark](benchmarks/RLengine_7.0_to_7.2.1_MaxEntities_Benchmark.png)

All measurements were recorded live on **NVIDIA GeForce RTX 5060 (7,895 MB VRAM, DirectX 12, 1600x900, VSync OFF)**.

---

## 📊 Live Generational Comparison (50k, 100k, and 1,000,000 Entities)

| Version | 50,000 Entities | 100,000 Entities | 1,000,000 Entities | Method |
| :--- | :---: | :---: | :---: | :--- |
| **RLengine 7.0** | `79.67 FPS` (`12.525 ms`) | `40.79 FPS` (`24.566 ms`) | `4.55 FPS` (`221.278 ms`) | Live Window (`--stress-test N`) |
| **RLengine 7.1** | **`782.53 FPS`** (`1.283 ms`) | **`475.27 FPS`** (`2.107 ms`) | **`55.92 FPS`** (`18.007 ms`) | Live Window (`--stress-test N`) |
| **RLengine 7.2 (`v7.2.0`)** | `506.86 FPS` (`1.973 ms`) | `325.46 FPS` (`3.073 ms`) | `46.80 FPS` (`21.367 ms`) | Smoke Bench (`--stress-test N --smoke-test`) |
| **RLengine 7.2.1 (`v7.2.1`)** | **`707.33 FPS`** (`1.415 ms`) | **`416.64 FPS`** (`2.406 ms`) | **`41.70 FPS`** (`24.212 ms`) | Live Window (`--stress-test N`, 5 Sub-Engines) |

---

## 🛠️ Reproduce Locally

```powershell
.\build\bin\Release\RLengine7.2.exe --stress-test 50000 --smoke-test 120
.\build\bin\Release\RLengine7.2.exe --stress-test 100000 --smoke-test 120
.\build\bin\Release\RLengine7.2.exe --stress-test 1000000 --smoke-test 30
```
