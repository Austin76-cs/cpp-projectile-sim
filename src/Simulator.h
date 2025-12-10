#pragma once
#include <vector>
#include <string>
#include "Projectile.h"

struct Telemetry {
    double time;
    Vector2 position;
    Vector2 velocity;
};

class Simulator {
public:
    Simulator(double timeStep, const Environment& env);

    // Runs until projectile.y < 0; returns telemetry log.
    std::vector<Telemetry> run(Projectile& proj);

    // Single integration step; appends telemetry. Returns true when finished (y < 0).
    bool step(Projectile& proj, double& time, std::vector<Telemetry>& log);

    // Write telemetry to CSV file.
    static void writeCsv(const std::string& filename, const std::vector<Telemetry>& data);

private:
    double dt_;
    Environment env_;

    // Acceleration due to forces at state (pos, vel).
    Vector2 acceleration(const Projectile& proj, const Vector2& position, const Vector2& velocity) const;

    // RK4 integrator for one step.
    void rk4Step(Projectile& proj, double dt) const;
};

