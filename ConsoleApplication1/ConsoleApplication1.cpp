#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <memory>
#include <algorithm>

#include "Vector.cpp"
#include "Ray.cpp"
#include "Intersection.cpp"
#include "Sphere.cpp"
#include "Light.cpp"
#include "Camera.cpp"
#include "RayTracer.cpp"

int main() 
{
    const int WIDTH = 800;
    const int HEIGHT = 600;

    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Ray Tracer with Camera Rotation");
    window.setFramerateLimit(60);

    sf::Texture texture;
    texture.create(WIDTH, HEIGHT);
    sf::Sprite sprite(texture);

    RayTracer rayTracer(WIDTH, HEIGHT);

    int currentPixel = 0;
    bool renderingComplete = false;

    float cameraSpeed = 0.9f;
    float rotationSpeed = 0.05f;  
    Vector3 cameraPosition = rayTracer.getCameraPosition();
    double cameraYaw = rayTracer.getCameraYaw();

    
    while (window.isOpen()) 
    {
        sf::Event event;
        while (window.pollEvent(event)) 
        {
            if (event.type == sf::Event::Closed) {window.close();}

            if (event.type == sf::Event::KeyPressed) 
            {
                bool cameraMoved = false;

                if (event.key.code == sf::Keyboard::W) 
                {
                    cameraPosition = cameraPosition + Vector3(0, 0, -cameraSpeed);
                    cameraMoved = true;
                }
                if (event.key.code == sf::Keyboard::S) 
                {
                    cameraPosition = cameraPosition + Vector3(0, 0, cameraSpeed);
                    cameraMoved = true;
                }
                if (event.key.code == sf::Keyboard::A) 
                {
                    cameraPosition = cameraPosition + Vector3(-cameraSpeed, 0, 0);
                    cameraMoved = true;
                }
                if (event.key.code == sf::Keyboard::D) 
                {
                    cameraPosition = cameraPosition + Vector3(cameraSpeed, 0, 0);
                    cameraMoved = true;
                }
                if (event.key.code == sf::Keyboard::Q) 
                {
                    cameraPosition = cameraPosition + Vector3(0, cameraSpeed, 0);
                    cameraMoved = true;
                }
                if (event.key.code == sf::Keyboard::E) 
                {
                    cameraPosition = cameraPosition + Vector3(0, -cameraSpeed, 0);
                    cameraMoved = true;
                }

                if (event.key.code == sf::Keyboard::Left) 
                {
                    cameraYaw -= rotationSpeed;
                    cameraMoved = true;
                }
                if (event.key.code == sf::Keyboard::Right) 
                {
                    cameraYaw += rotationSpeed;
                    cameraMoved = true;
                }

                if (cameraMoved) 
                {
                    renderingComplete = false;
                    currentPixel = 0;
                    rayTracer.clearBuffer();
                    rayTracer.updateCamera(cameraPosition, cameraYaw);
                }
            }
        }

        if (!renderingComplete) 
        {
            for (int i = 0; i < 1000 && currentPixel < WIDTH * HEIGHT; ++i) 
            {
                int x = currentPixel % WIDTH;
                int y = currentPixel / WIDTH;
                rayTracer.renderPixel(x, y);
                currentPixel++;
            }

            if (currentPixel >= WIDTH * HEIGHT) 
            {
                renderingComplete = true;
                std::cout << "Rendering complete! Camera Yaw: " << cameraYaw << std::endl;
            }

            rayTracer.drawToTexture(texture);
        }

        window.clear();
        window.draw(sprite);
        window.display();

        if (!renderingComplete) 
        {
            std::cout << "Rendering: " << (currentPixel * 100) / (WIDTH * HEIGHT) << "% - Camera Yaw: " << cameraYaw << "\r";
            std::cout.flush();
        }
    }

    return 0;
}