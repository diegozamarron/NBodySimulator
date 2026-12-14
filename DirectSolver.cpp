//
// Created by diego on 12/13/2026.
//

#include "DirectSolver.h"
#include <cmath>

void DirectSolver::computeAccelerations(std::vector<Particle> &particles) {
    for (Particle &p : particles) {
        p.setAcceleration(calcAccel(p,particles));
    }
}

Vector2D DirectSolver::gravityFrom(const Particle &a, const Particle &b) {
    Vector2D d = b.getPosition() - a.getPosition();
    double r = d.length();
    double s = sqrt(r*r + eps*eps);
    double strength = G * b.getMass() / (s*s*s);
    return d * strength;
}

Vector2D DirectSolver::calcAccel(const Particle &a, const std::vector<Particle> &particles) {
    Vector2D totalAccel(0,0);
    for (const Particle &p : particles) {
        if (&p != &a) {
            totalAccel = totalAccel + gravityFrom(a, p);
        }
    }
    return totalAccel;
}
