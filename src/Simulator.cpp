#include "Simulator.h"
#include <fstream>
#include <iomanip>

Simulator::Simulator(double timeStep, const Environment& env)
    : dt_(timeStep), env_(env) {}

Vector2 Simulator::acceleration(const Projectile& proj, const Vector2& position, const Vector2& velocity) const {
    // Relative velocity w.r.t. wind
    Vector2 relVel = velocity - env_.wind;
    double speed = relVel.norm();

    // Drag force magnitude: 0.5 * rho * v^2 * Cd * A
    double dragMag = 0.5 * env_.airDensity * speed * speed * proj.dragCoefficient() * proj.crossSection();

    // Drag direction is opposite to relative velocity
    Vector2 dragForce = speed > 0.0 ? relVel * (-dragMag / speed) : Vector2{0.0, 0.0};

    // Gravity force
    Vector2 gravityForce{0.0, proj.mass() * env_.gravity};

    // Total acceleration
    Vector2 totalForce = dragForce + gravityForce;
    return totalForce / proj.mass();
}

void Simulator::rk4Step(Projectile& proj, double dt) const {
    const Vector2 p0 = proj.position();
    const Vector2 v0 = proj.velocity();

    // k1
    Vector2 a1 = acceleration(proj, p0, v0);
    Vector2 k1_p = v0;
    Vector2 k1_v = a1;

    // k2
    Vector2 p2 = p0 + k1_p * (dt * 0.5);
    Vector2 v2 = v0 + k1_v * (dt * 0.5);
    Vector2 a2 = acceleration(proj, p2, v2);
    Vector2 k2_p = v2;
    Vector2 k2_v = a2;

    // k3
    Vector2 p3 = p0 + k2_p * (dt * 0.5);
    Vector2 v3 = v0 + k2_v * (dt * 0.5);
    Vector2 a3 = acceleration(proj, p3, v3);
    Vector2 k3_p = v3;
    Vector2 k3_v = a3;

    // k4
    Vector2 p4 = p0 + k3_p * dt;
    Vector2 v4 = v0 + k3_v * dt;
    Vector2 a4 = acceleration(proj, p4, v4);
    Vector2 k4_p = v4;
    Vector2 k4_v = a4;

    Vector2 pNext = p0 + (k1_p + k2_p * 2.0 + k3_p * 2.0 + k4_p) * (dt / 6.0);
    Vector2 vNext = v0 + (k1_v + k2_v * 2.0 + k3_v * 2.0 + k4_v) * (dt / 6.0);

    proj.setPosition(pNext);
    proj.setVelocity(vNext);
}

std::vector<Telemetry> Simulator::run(Projectile& proj) {
    std::vector<Telemetry> log;
    double t = 0.0;
    while (!step(proj, t, log)) {
        // loop until finished
    }
    return log;
}

void Simulator::writeCsv(const std::string& filename, const std::vector<Telemetry>& data) {
    std::ofstream out(filename);
    out << "Time,PosX,PosY,VelX,VelY\n";
    out << std::fixed << std::setprecision(6);
    for (const auto& entry : data) {
        out << entry.time << ','
            << entry.position.x << ','
            << entry.position.y << ','
            << entry.velocity.x << ','
            << entry.velocity.y << '\n';
    }
}

bool Simulator::step(Projectile& proj, double& time, std::vector<Telemetry>& log) {
    if (log.empty()) {
        // initial sample
        log.push_back({time, proj.position(), proj.velocity()});
    }

    if (proj.position().y < 0.0) {
        return true;
    }

    rk4Step(proj, dt_);
    time += dt_;
    log.push_back({time, proj.position(), proj.velocity()});

    return proj.position().y < 0.0;
}

