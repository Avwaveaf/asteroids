#ifndef PARTICLE_H
#define PARTICLE_H

#include <SFML/Graphics.hpp>
#include "Utils.h"

// Single particle for explosion effects
class Particle {
public:
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color color;
    float lifetime;      // Time until particle disappears
    float maxLifetime;   // Original lifetime (for fade calculation)
    float size;          // Particle size
    bool alive;
    
    Particle(float x, float y, sf::Vector2f vel, sf::Color col, float life, float sz);
    
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
};

// Manages multiple particles for explosion effects
class ParticleSystem {
private:
    std::vector<Particle> particles;
    
public:
    // Create explosion at position with given color
    void createExplosion(float x, float y, sf::Color color, int particleCount = 20);
    
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    
    // Clean up dead particles
    void cleanup();
};

#endif // PARTICLE_H