//
// Created by diego on 12/13/2026.
//

#ifndef NBODYSIMULATOR_DIRECTSOLVER_H
#define NBODYSIMULATOR_DIRECTSOLVER_H
#include "ForceCalculator.h"
#include "Constants.h"


class DirectSolver : public ForceCalculator {
public:
    void computeAccelerations(std::vector<Particle> &particles) override;
private:
    static Vector2D gravityFrom(const Particle &a, const Particle &b);
    static Vector2D calcAccel(const Particle &a, const std::vector<Particle>& particles);
};


#endif //NBODYSIMULATOR_DIRECTSOLVER_H
