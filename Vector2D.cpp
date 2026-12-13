//
// Created by diego on 12/13/2026.
//

#include "Vector2D.h"

#include <cmath>

bool Vector2D::operator==(const Vector2D &v) const {
    return (x == v.x && y == v.y);
}

Vector2D Vector2D::operator-(const Vector2D &v) const {
    return Vector2D(x - v.x, y - v.y);
}

Vector2D Vector2D::operator+(const Vector2D &v) const {
    return Vector2D(x + v.x, y + v.y);
}

Vector2D Vector2D::operator*(const double s) const {
    return Vector2D(x * s, y * s);
}

double Vector2D::length() const {
    return std::sqrt(x*x + y*y);
}
