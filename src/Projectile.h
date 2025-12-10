#pragma once
#include "Vector2.h"

struct Environment {
    double airDensity{1.225};   // kg/m^3
    Vector2 wind{0.0, 0.0};     // m/s
    double gravity{-9.81};      // m/s^2 (negative downward)
};

class Projectile {
public:
    Projectile(double mass, double dragCoeff, double area,
               const Vector2& position, const Vector2& velocity);

    double mass() const { return mass_; }
    double dragCoefficient() const { return dragCoefficient_; }
    double crossSection() const { return crossSection_; }

    const Vector2& position() const { return position_; }
    const Vector2& velocity() const { return velocity_; }

    void setPosition(const Vector2& p) { position_ = p; }
    void setVelocity(const Vector2& v) { velocity_ = v; }

private:
    double mass_{1.0};
    double dragCoefficient_{0.0};
    double crossSection_{0.0};
    Vector2 position_;
    Vector2 velocity_;
};

