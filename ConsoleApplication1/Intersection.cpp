#pragma once
#include "Vector.cpp"

struct Intersection 
{
    bool hit;
    double distance;
    Vector3 point;
    Vector3 normal;
    Vector3 color;

    Intersection() : hit(false), distance(0) {}
};