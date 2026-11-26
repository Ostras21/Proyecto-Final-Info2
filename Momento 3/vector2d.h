#ifndef VECTOR2D_H
#define VECTOR2D_H

// par de coordenadas, se usa para posicion y velocidad
struct Vector2D {
    float x;
    float y;

    Vector2D(float px = 0, float py = 0) : x(px), y(py) {}
};

#endif // VECTOR2D_H
