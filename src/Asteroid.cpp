#include "Asteroid.h"
#include <random>
#include <cmath>

Asteroid::Asteroid(float x, float y, int asteroidSize)
    : GameObject(x, y, 0)  // Radius set below based on size
    , size(asteroidSize)
{
    // Set size-dependent properties
    if (size == 2) {          // Large asteroid
        radius = 40;
        shape.setRadius(40);
    } else if (size == 1) {   // Medium asteroid
        radius = 25;
        shape.setRadius(25);
    } else {                  // Small asteroid
        radius = 15;
        shape.setRadius(15);
    }
    
    // Style the asteroid
    shape.setFillColor(sf::Color::Transparent);
    shape.setOutlineColor(sf::Color::White);
    shape.setOutlineThickness(2);
    shape.setOrigin(sf::Vector2f(radius, radius));  // Center the shape
    
    // Give asteroid random velocity
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> angleDist(0, 2 * PI);
    std::uniform_real_distribution<> speedDist(50, 100);
    
    float angle = angleDist(gen);
    float speed = speedDist(gen);
    
    velocity.x = std::cos(angle) * speed;
    velocity.y = std::sin(angle) * speed;
}

void Asteroid::update(float deltaTime) {
    // Just call parent update (handles movement and wrapping)
    GameObject::update(deltaTime);
}

void Asteroid::draw(sf::RenderWindow& window) {
    shape.setPosition(position);
    window.draw(shape);
}

int Asteroid::getSize() const {
    return size;
}

std::vector<std::unique_ptr<Asteroid>> Asteroid::split() {
    std::vector<std::unique_ptr<Asteroid>> pieces;
    
    // Only split if not already smallest size
    if (size > 0) {
        // Create 2 smaller asteroids
        for (int i = 0; i < 2; i++) {
            pieces.push_back(std::make_unique<Asteroid>(position.x, position.y, size - 1));
        }
    }
    
    return pieces;
}