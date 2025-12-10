#include "Projectile.h"

Projectile::Projectile(double mass, double dragCoeff, double area,
                       const Vector2& position, const Vector2& velocity)
    : mass_(mass),
      dragCoefficient_(dragCoeff),
      crossSection_(area),
      position_(position),
      velocity_(velocity) {}

