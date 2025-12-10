# High-Fidelity Projectile Motion Simulator

A C++17 demo of projectile motion with quadratic drag, wind, and gravity using a 4th-order Runge–Kutta integrator. Telemetry is written to `trajectory.csv`, and a Python helper plots the trajectory.

## Project Layout
- `CMakeLists.txt` — CMake build config.
- `src/Vector2.h` — 2D vector utilities.
- `src/Projectile.h/.cpp` — projectile state (mass, drag coefficient, cross-section).
- `src/Simulator.h/.cpp` — RK4 integrator, drag and gravity, CSV writer.
- `src/main.cpp` — example artillery-shot setup (45° at 800 m/s).
- `plot_trajectory.py` — Matplotlib plot of `trajectory.csv`.

## Build (Windows, PowerShell with CMake & MSVC)
```pwsh
cd "C:\Users\popta\Desktop\Physics Sim"
cmake -S . -B build
cmake --build build
```
The executable is at `build\Debug\simulator.exe` for Debug builds (or `build\Release\simulator.exe` if you build Release).

## Run Simulation
```pwsh
.\build\Debug\simulator.exe
```
Outputs `trajectory.csv` in the project root with columns: `Time,PosX,PosY,VelX,VelY`.

## Plot Trajectory (Python 3 + matplotlib)
```pwsh
python plot_trajectory.py
```
Displays the downrange (`x`) vs altitude (`y`) trajectory.

## Adjusting Parameters
Edit `src/main.cpp` to change:
- Environment: `airDensity`, `wind`, `gravity`
- Projectile: `mass`, `dragCoeff`, `area`
- Launch: `launchSpeed`, `launchAngleDeg`
- Timestep: `dt`

Rebuild after changes:
```pwsh
cmake --build build
```

## Notes
- Integration uses RK4 (not Euler).
- Drag model: `F_drag = 0.5 * rho * v^2 * Cd * A`, opposing relative wind.

