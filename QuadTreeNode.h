//
// Created by diego on 12/15/2026.
//

#ifndef NBODYSIMULATOR_QUADTREENODE_H
#define NBODYSIMULATOR_QUADTREENODE_H
#include "Particle.h"
#include "Vector2D.h"


struct QuadTreeNode {
    Vector2D center;
    double halfWidth = 0.0;
    Particle* body = nullptr;
    QuadTreeNode* children[4] = {};
    double totalMass = 0.0;
    Vector2D centerMass;
    ~QuadTreeNode();
    [[nodiscard]] int quadrantFor(const Vector2D &pos) const;
    void subdivide();
};


#endif //NBODYSIMULATOR_QUADTREENODE_H
