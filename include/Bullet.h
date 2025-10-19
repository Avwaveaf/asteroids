
#ifndef BULLET_H
#define BULLET_H

#include "GameObject.h"

class Bullet : public GameObject {
private:
    sf::CircleShape shape;    // Visual representation
    float lifetime;           // Time before bullet disappears
    
public:
    // Constructor - creates bullet at position, moving in direction
    Bullet(float x, float y, sf::Vector2f direction, float speed);
    
    // Override update to handle lifetime
    void update(float deltaTime) override;
    
    // Override draw
    void draw(sf::RenderWindow& window) override;
};

#endif // BULLET_H