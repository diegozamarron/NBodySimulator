//
// Created by diego on 12/13/2026.
//

#ifndef NBODYSIMULATOR_FORCECALCULATOR_H
#define NBODYSIMULATOR_FORCECALCULATOR_H
#include <vector>

#include "Particle.h"


class ForceCalculator {
    public:
    virtual ~ForceCalculator() = default;
    virtual void computeAccelerations(std::vector<Particle>& particles) = 0;

};


#endif //NBODYSIMULATOR_FORCECALCULATOR_H
