#include "Bullet.h"

Bullet::Bullet(float x, float y, sf::Vector2f direction, float speed)
    : GameObject(x, y, 3)     // Small radius (3 pixels)
    , lifetime(2.0f)          // Bullet lasts 2 seconds
{
    // Set velocity based on direction and speed
    velocity = direction * speed;
    
    // Create small circle for bullet
    shape.setRadius(3);
    shape.setFillColor(sf::Color::White);
    shape.setOrigin(sf::Vector2f(3, 3));  // Center the circle
}

void Bullet::update(float deltaTime) {
    // Call parent update (handles movement)
    GameObject::update(deltaTime);
    
    // Decrease lifetime
    lifetime -= deltaTime;
    
    // Mark as dead when lifetime expires
    if (lifetime <= 0) {
        alive = false;
    }
}

void Bullet::draw(sf::RenderWindow& window) {
    shape.setPosition(position);
    window.draw(shape);
}