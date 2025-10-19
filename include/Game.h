#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Ship.h"
#include "Bullet.h"
#include "Asteroid.h"
#include "Particle.h"

// Main game class - manages everything
class Game {
private:
    // Window to draw on
    sf::RenderWindow window;
    
    // Game objects
    Ship ship;
    std::vector<std::unique_ptr<Bullet>> bullets;
    std::vector<std::unique_ptr<Asteroid>> asteroids;
    ParticleSystem particleSystem;  // Add particle system
    
    // Game state
    sf::Clock clock;         // For delta time calculation
    int score;
    bool gameOver;
    
    // Private helper methods
    void handleEvents();     // Process keyboard/window events
    void update(float deltaTime);
    void render();
    void checkCollisions();
    void cleanupDeadObjects();
    void spawnAsteroids(int count);
    
public:
    // Constructor
    Game();
    
    // Main game loop
    void run();
    
    // Restart game
    void restart();
};

#endif // GAME_H