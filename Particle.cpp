//
// Created by diego on 12/13/2026.
//

#include "Particle.h"

Particle::Particle(const Vector2D position, const Vector2D velocity, const double mass) {
    this->position = position;
    this->velocity = velocity;
    this->mass = mass;
}

void Particle::update(double dt) {
    velocity = velocity + (acceleration * dt);
    position = position + (velocity*dt);
}

Vector2D Particle::getPosition() const {
    return position;
}

Vector2D Particle::getVelocity() const {
    return velocity;
}

Vector2D Particle::getAcceleration() const {
    return acceleration;
}

double Particle::getMass() const {
    return mass;
}

void Particle::setAcceleration(const Vector2D &acceleration) {
    this->acceleration = acceleration;
}
