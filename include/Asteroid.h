#ifndef ASTEROID_H
#define ASTEROID_H

#include "GameObject.h"
#include <vector>
#include <memory>

class Asteroid : public GameObject {
private:
    sf::CircleShape shape;
    int size;  // 0=small, 1=medium, 2=large
    
public:
    // Constructor - create asteroid at position with given size
    Asteroid(float x, float y, int asteroidSize);
    
    // Override update
    void update(float deltaTime) override;
    
    // Override draw
    void draw(sf::RenderWindow& window) override;
    
    // Get asteroid size
    int getSize() const;
    
    // Split asteroid into smaller pieces
    // Returns vector of smaller asteroids (or empty if too small)
    std::vector<std::unique_ptr<Asteroid>> split();
};

#endif // ASTEROID_Hs