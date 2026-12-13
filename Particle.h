//
// Created by diego on 12/13/2026.
//

#ifndef NBODYSIMULATOR_PARTICLE_H
#define NBODYSIMULATOR_PARTICLE_H

#include "Vector2D.h"


class Particle {
private:
    Vector2D position;
    Vector2D velocity;
    Vector2D acceleration;
    double mass;

public:
    explicit Particle(Vector2D position = Vector2D(0,0), Vector2D velocity = Vector2D(0,0), double mass = 10);

    void update(double dt);

    [[nodiscard]] Vector2D getPosition() const;
    [[nodiscard]] Vector2D getVelocity() const;
    [[nodiscard]] Vector2D getAcceleration() const;
    [[nodiscard]] double getMass() const;
    void setAcceleration(const Vector2D &acceleration);

};


#endif //NBODYSIMULATOR_PARTICLE_H
