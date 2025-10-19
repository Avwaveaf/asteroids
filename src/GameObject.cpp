#include "GameObject.h"
#include <cmath>

// Constructor implementation
// This is called when you create: GameObject obj(100, 200, 15);
GameObject::GameObject(float x, float y, float r)
    : position(x, y)      // Initialize position
    , velocity(0, 0)      // Start with no movement
    , rotation(0)         // Start facing right (0 degrees)
    , radius(r)           // Set collision radius
    , alive(true)         // Object starts alive
{
    // Constructor body (empty because we used initializer list above)
}

// Update function - called every frame
void GameObject::update(float deltaTime) {
    // Move object based on velocity
    // deltaTime makes movement frame-rate independent
    position += velocity * deltaTime;
    
    // Wrap around screen edges
    position = wrapPosition(position);
}

// Collision detection using circle-circle collision
bool GameObject::collidesWith(const GameObject& other) const {
    // Calculate distance between centers
    float dist = distance(position, other.position);
    
    // Objects collide if distance is less than sum of radii
    return dist < (radius + other.radius);
}