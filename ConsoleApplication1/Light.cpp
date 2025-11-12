#pragma once
#include "Vector.cpp"

class Light 
{
public:
    Vector3 position;
    Vector3 color;
    double intensity;

    Light(const Vector3& position, const Vector3& color, double intensity): position(position), color(color), intensity(intensity) {}
};
