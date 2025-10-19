#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <SFML/Graphics.hpp>
#include "Utils.h"

// Base class for all game objects
// This demonstrates INHERITANCE - Ship, Asteroid, Bullet will inherit from this
class GameObject {
public:
    // Position in world space
    sf::Vector2f position;
    
    // Velocity (speed and direction)
    sf::Vector2f velocity;
    
    // Rotation angle in degrees
    float rotation;
    
    // Collision radius (for circle collision detection)
    float radius;
    
    // Is this object still active?
    bool alive;
    
    // Constructor - called when creating a new object
    GameObject(float x, float y, float r);
    
    // Virtual destructor - important for inheritance!
    virtual ~GameObject() = default;
    
    // Update object state (called every frame)
    // 'virtual' means child classes can override this
    virtual void update(float deltaTime);
    
    // Draw the object to the window
    // '= 0' makes this PURE VIRTUAL - child classes MUST implement this
    virtual void draw(sf::RenderWindow& window) = 0;
    
    // Check collision with another object
    bool collidesWith(const GameObject& other) const;
};

#endif // GAMEOBJECT_H