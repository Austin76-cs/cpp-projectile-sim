#include <cmath>
#include <iostream>
#include "Simulator.h"

int main() {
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
}

