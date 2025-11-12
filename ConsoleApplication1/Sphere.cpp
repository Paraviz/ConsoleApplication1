#pragma once
#include "Ray.cpp"
#include "Intersection.cpp"
#include <cmath>
#include <limits>

class Sphere 
{
private:
    Vector3 center;
    double radius;
    Vector3 sphereColor;

public:
    Sphere(const Vector3& center, double radius, const Vector3& color): center(center), radius(radius), sphereColor(color) {}

    Intersection intersect(const Ray& ray) const 
    {
        Intersection result;

        Vector3 oc = ray.origin - center;
        double a = ray.direction.dot(ray.direction);
        double b = 2.0 * oc.dot(ray.direction);
        double c = oc.dot(oc) - radius * radius;

        double discriminant = b * b - 4 * a * c;

        if (discriminant < 0) 
        {
            result.hit = false;
            return result;
        }

        double sqrtDiscriminant = std::sqrt(discriminant);
        double t1 = (-b - sqrtDiscriminant) / (2.0 * a);
        double t2 = (-b + sqrtDiscriminant) / (2.0 * a);

        double t = (t1 > 0) ? t1 : t2;
        if (t <= 0) 
        {
            result.hit = false;
            return result;
        }

        result.hit = true;
        result.distance = t;
        result.point = ray.origin + ray.direction * t;
        result.normal = (result.point - center).normalize();
        result.color = sphereColor;

        return result;
    }
};