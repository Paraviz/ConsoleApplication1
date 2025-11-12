#pragma once
#include "Ray.cpp"
#include <cmath>

class Camera 
{
public:
    Vector3 position;
    Vector3 target;
    Vector3 up;
    double fov;
    double yaw;  

    Camera(const Vector3& position, const Vector3& target, const Vector3& up, double fov): position(position), target(target), up(up), fov(fov), yaw(0.0) {}

    
    Vector3 getDirection() const 
    {
        Vector3 baseDirection = (target - position).normalize();
        return baseDirection.rotateY(yaw);
    }

    Ray getRay(double x, double y, int screenWidth, int screenHeight) const 
    {
        double ndcX = (x + 0.5) / screenWidth;
        double ndcY = (y + 0.5) / screenHeight;

        double screenX = (2.0 * ndcX - 1.0) * (static_cast<double>(screenWidth) / screenHeight);
        double screenY = (1.0 - 2.0 * ndcY);

        double aspectRatio = static_cast<double>(screenWidth) / screenHeight;
        Vector3 direction(screenX * std::tan(fov * 0.5), screenY * std::tan(fov * 0.5), -1.0);

        direction = direction.rotateY(yaw);
        direction = direction.normalize();

        return Ray(position, direction);
    }

    void rotate(double angle) 
    {
        yaw += angle;
    }
};