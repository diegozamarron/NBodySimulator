//
// Created by diego on 12/15/2026.
//

#include "QuadTreeNode.h"

QuadTreeNode::~QuadTreeNode() {
    for (const QuadTreeNode* node : children) {
        delete node;
    }
}

int QuadTreeNode::quadrantFor(const Vector2D &pos) const {
    if (pos.y < center.y) {
        if (pos.x > center.x) {
            return 1;
        }
        else {
            return 0;
        }
    }
    else {
        if (pos.x > center.x) {
            return 3;
        }
        else {
            return 2;
        }
    }
}

void QuadTreeNode::subdivide() {
    children[0] = new QuadTreeNode();
    children[0]->halfWidth = halfWidth/2;
    children[0]->center = center + Vector2D{-halfWidth/2.0, -halfWidth/2.0};
    children[1] = new QuadTreeNode();
    children[1]->halfWidth = halfWidth/2;
    children[1]->center = center + Vector2D{halfWidth/2.0, -halfWidth/2.0};
    children[2] = new QuadTreeNode();
    children[2]->halfWidth = halfWidth/2;
    children[2]->center = center + Vector2D{-halfWidth/2.0, halfWidth/2.0};
    children[3] = new QuadTreeNode();
    children[3]->halfWidth = halfWidth/2;
    children[3]->center = center + Vector2D{halfWidth/2.0, halfWidth/2.0};
}

void QuadTreeNode::insert(Particle *particle) {
    centerMass = ((centerMass*totalMass)+(particle->getPosition()*particle->getMass())) * (1.0/(totalMass+particle->getMass()));
    totalMass += particle->getMass();
    if (children[0] == nullptr) {
        if (body == nullptr) {
            body = particle;
        }
        else if (halfWidth >= minHalfWidth) {
            subdivide();
            children[quadrantFor(particle->getPosition())]->insert(particle);
            children[quadrantFor(body->getPosition())]->insert(body);
            body = nullptr;
        }
    }
    else {
        children[quadrantFor(particle->getPosition())]->insert(particle);
    }
}
