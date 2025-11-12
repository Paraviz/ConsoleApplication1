#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>
#include <limits>
#include "Sphere.cpp"
#include "Light.cpp"
#include "Camera.cpp"

class RayTracer 
{
private:
    int width, height;
    std::vector<Vector3> framebuffer;
    std::vector<std::shared_ptr<Sphere>> spheres;
    std::vector<Light> lights;
    Camera camera;

public:
    RayTracer(int width, int height): width(width), height(height), framebuffer(width* height), camera(Vector3(0, 0, 5), Vector3(0, 0, -1), Vector3(0, 1, 0), 1.0) 
    {
        spheres.push_back(std::make_shared<Sphere>(Vector3(0, 0, -2), 1.0, Vector3(1.0, 0.2, 0.2))); 
        spheres.push_back(std::make_shared<Sphere>(Vector3(2, 0, -3), 1.0, Vector3(0.2, 1.0, 0.2))); 
        spheres.push_back(std::make_shared<Sphere>(Vector3(-2, 0, -3), 1.0, Vector3(0.2, 0.2, 1.0))); 
        spheres.push_back(std::make_shared<Sphere>(Vector3(0, -101, -2), 100.0, Vector3(0.8, 0.8, 0.8))); 

        lights.push_back(Light(Vector3(2, 3, 2), Vector3(1, 1, 1), 1.0));
        lights.push_back(Light(Vector3(-2, 3, 1), Vector3(0.5, 0.5, 1.0), 0.5));
    }

    bool isInShadow(const Vector3& point, const Light& light) 
    {
        Vector3 toLight = light.position - point;
        double distanceToLight = toLight.length();
        Ray shadowRay(point + toLight.normalize() * 0.001, toLight.normalize());

        for (const auto& sphere : spheres) 
        {
            Intersection intersection = sphere->intersect(shadowRay);
            if (intersection.hit && intersection.distance < distanceToLight) return true;
        }

        return false;
    }

    Vector3 calculateColor(const Intersection& intersection) 
    {
        Vector3 finalColor(0, 0, 0);

        for (const auto& light : lights) 
        {
            Vector3 toLight = (light.position - intersection.point).normalize();

            double diffuse = std::max(0.0, intersection.normal.dot(toLight));

            if (isInShadow(intersection.point, light)) diffuse *= 0.1; 

            Vector3 lightContribution = intersection.color * diffuse * light.intensity;
            finalColor = finalColor + lightContribution;
        }

        finalColor.x = std::min(1.0, std::max(0.0, finalColor.x));
        finalColor.y = std::min(1.0, std::max(0.0, finalColor.y));
        finalColor.z = std::min(1.0, std::max(0.0, finalColor.z));

        return finalColor;
    }

    Vector3 traceRay(const Ray& ray) 
    {
        Intersection closestIntersection;
        closestIntersection.distance = std::numeric_limits<double>::max();

        for (const auto& sphere : spheres) 
        {
            Intersection intersection = sphere->intersect(ray);
            if (intersection.hit && intersection.distance < closestIntersection.distance) closestIntersection = intersection;
            
        }

        if (closestIntersection.hit) return calculateColor(closestIntersection);

        double t = 0.5 * (ray.direction.y + 1.0);
        return Vector3(1.0, 1.0, 1.0) * (1.0 - t) + Vector3(0.5, 0.7, 1.0) * t;
    }

    void renderPixel(int x, int y) 
    {
        Ray ray = camera.getRay(x, y, width, height);
        Vector3 color = traceRay(ray);
        framebuffer[y * width + x] = color;
    }

    void updateCamera(const Vector3& newPosition, double newYaw) 
    {
        camera.position = newPosition;
        camera.yaw = newYaw;
    }

    void rotateCamera(double angle) 
    {
        camera.rotate(angle);
    }

    Vector3 getCameraPosition() const 
    {
        return camera.position;
    }

    double getCameraYaw() const 
    {
        return camera.yaw;
    }

    void drawToTexture(sf::Texture& texture) 
    {
        sf::Uint8* pixels = new sf::Uint8[width * height * 4];

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                int index = (y * width + x) * 4;
                Vector3 color = framebuffer[y * width + x];

                pixels[index] = static_cast<sf::Uint8>(color.x * 255);     
                pixels[index + 1] = static_cast<sf::Uint8>(color.y * 255); 
                pixels[index + 2] = static_cast<sf::Uint8>(color.z * 255); 
                pixels[index + 3] = 255;                                   
            }
        }

        texture.update(pixels);
        delete[] pixels;
    }

    void clearBuffer() 
    {
        std::fill(framebuffer.begin(), framebuffer.end(), Vector3(0, 0, 0));
    }
};
