#ifndef SHIP_H
#define SHIP_H

#include "GameObject.h"

// Ship class inherits from GameObject
// The ': public GameObject' means Ship IS-A GameObject
class Ship : public GameObject {
private:
    // Visual representation (triangle shape)
    sf::ConvexShape shape;
    
    // Physics properties
    float acceleration;    // How fast ship speeds up
    float rotationSpeed;   // How fast ship rotates
    float maxSpeed;        // Speed limit
    
public:
    // Constructor
    Ship(float x, float y);
    
    // Handle keyboard input
    void handleInput(float deltaTime);
    
    // Point ship towards mouse cursor
    void aimAtMouse(const sf::RenderWindow& window);
    
    // Override base class update
    void update(float deltaTime) override;
    
    // Update with mouse aiming
    void updateWithMouse(float deltaTime, const sf::RenderWindow& window);
    
    // Override base class draw
    void draw(sf::RenderWindow& window) override;
    
    // Get the direction ship is facing (for shooting)
    sf::Vector2f getForwardVector() const;
};

#endif // SHIP_H