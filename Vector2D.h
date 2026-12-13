//
// Created by diego on 12/13/2026.
//

#ifndef NBODYSIMULATOR_VECTOR2D_H
#define NBODYSIMULATOR_VECTOR2D_H


struct Vector2D {

    double x = 0.0;
    double y = 0.0;
    bool operator==(const Vector2D &v) const;
    Vector2D operator-(const Vector2D &v) const;
    Vector2D operator+(const Vector2D &v) const;
    Vector2D operator*(const double s) const;
    [[nodiscard]] double length() const;

};


#endif //NBODYSIMULATOR_VECTOR2D_H
