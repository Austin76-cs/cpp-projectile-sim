#include <cmath>
#include <iostream>
#include "Simulator.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#include <emscripten/bind.h>
#endif

int main() {
#ifndef __EMSCRIPTEN__
    // Environment setup
    Environment env;
    env.airDensity = 1.225;        // sea level
    env.wind = Vector2{0.0, 0.0};  // no wind
    env.gravity = -9.81;           // m/s^2

    // Projectile: example artillery shell
    double mass = 46.7;          // kg (approx 155mm shell)
    double dragCoeff = 0.295;    // typical streamlined shell
    double area = 0.01885;       // m^2 cross-section

    // Launch conditions
    double launchSpeed = 800.0;           // m/s
    double launchAngleDeg = 45.0;
    constexpr double pi = 3.14159265358979323846;
    double launchAngleRad = launchAngleDeg * pi / 180.0;
    Vector2 initialPos{0.0, 0.0};
    Vector2 initialVel{
        launchSpeed * std::cos(launchAngleRad),
        launchSpeed * std::sin(launchAngleRad)
    };

    Projectile projectile(mass, dragCoeff, area, initialPos, initialVel);

    double dt = 0.01; // time step in seconds
    Simulator simulator(dt, env);

    auto telemetry = simulator.run(projectile);
    Simulator::writeCsv("trajectory.csv", telemetry);

    std::cout << "Simulation complete. Points: " << telemetry.size() << "\n";
    std::cout << "Trajectory written to trajectory.csv\n";
    return 0;
#else
    // In WASM, main can remain minimal; actual simulation is driven from JS.
    return 0;
#endif
}

#ifdef __EMSCRIPTEN__
namespace {
    std::unique_ptr<Simulator> g_sim;
    std::unique_ptr<Projectile> g_proj;
    std::vector<Telemetry> g_log;
    double g_time = 0.0;
    bool g_finished = false;
}

void sim_loop() {
    // Run multiple physics steps per frame so the simulation finishes quickly in-browser.
    constexpr int stepsPerFrame = 500;
    if (!g_finished && g_sim && g_proj) {
        for (int i = 0; i < stepsPerFrame && !g_finished; ++i) {
            g_finished = g_sim->step(*g_proj, g_time, g_log);
        }
        if (g_finished) {
            emscripten_cancel_main_loop();
        }
    }
}

void start_simulation(double mass,
                      double dragCoeff,
                      double area,
                      double launchSpeed,
                      double launchAngleDeg,
                      double windX,
                      double windY,
                      double airDensity,
                      double gravity,
                      double dt) {
    // Environment setup (defaults mirrored from desktop, override via parameters)
    Environment env;
    env.airDensity = airDensity;
    env.wind = Vector2{windX, windY};
    env.gravity = gravity;

    constexpr double pi = 3.14159265358979323846;
    double launchAngleRad = launchAngleDeg * pi / 180.0;
    Vector2 initialPos{0.0, 0.0};
    Vector2 initialVel{
        launchSpeed * std::cos(launchAngleRad),
        launchSpeed * std::sin(launchAngleRad)
    };

    g_proj = std::make_unique<Projectile>(mass, dragCoeff, area, initialPos, initialVel);
    g_sim = std::make_unique<Simulator>(dt, env);
    g_log.clear();
    g_time = 0.0;
    g_finished = false;

    emscripten_set_main_loop(sim_loop, 0, 1);
}

emscripten::val get_trajectory() {
    // Return as array of JS objects
    emscripten::val arr = emscripten::val::array();
    for (size_t i = 0; i < g_log.size(); ++i) {
        const auto& e = g_log[i];
        emscripten::val obj = emscripten::val::object();
        obj.set("time", e.time);
        obj.set("posX", e.position.x);
        obj.set("posY", e.position.y);
        obj.set("velX", e.velocity.x);
        obj.set("velY", e.velocity.y);
        arr.set(i, obj);
    }
    return arr;
}

EMSCRIPTEN_BINDINGS(projectile_module) {
    emscripten::function("start_simulation", &start_simulation);
    emscripten::function("get_trajectory", &get_trajectory);
}
#endif

