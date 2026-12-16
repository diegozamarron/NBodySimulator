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
