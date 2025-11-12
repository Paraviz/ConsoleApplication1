#ifndef VECTOR


#include <cmath>

#pragma once
#define VECTOR

struct Vector3
{
    double x, y, z;

    Vector3() : x(0), y(0), z(0) {}
    Vector3(double x, double y, double z) : x(x), y(y), z(z) {}

  
    Vector3 operator+(const Vector3& other) const 
    {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    Vector3 operator-(const Vector3& other) const 
    {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    Vector3 operator*(double scalar) const 
    {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }

    Vector3 operator/(double scalar) const 
    {
        return Vector3(x / scalar, y / scalar, z / scalar);
    }

 
    double dot(const Vector3& other) const 
    {
        return x * other.x + y * other.y + z * other.z;
    }

    Vector3 cross(const Vector3& other) const 
    {
        return Vector3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }

    double length() const {return std::sqrt(x * x + y * y + z * z);}

    Vector3 normalize() const 
    {
        double len = length();
        if (len > 0) {return *this / len;}
        return *this;
    }

    Vector3 rotateY(double angle) const 
    {
        double cosA = std::cos(angle);
        double sinA = std::sin(angle);
        return Vector3(x * cosA - z * sinA, y, x * sinA + z * cosA);
    }
};
#endif VECTOR