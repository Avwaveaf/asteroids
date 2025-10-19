#include "Game.h"
#include <random>
#include <algorithm>
#include <cmath>

Game::Game()
    : window(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGHT}), "Asteroids"),
      ship(SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f),
      particleSystem(),
      score(0),
      gameOver(false)
{
    window.setFramerateLimit(60);
    spawnAsteroids(4); // start with 4 asteroids
}

void Game::handleEvents()
{
    while (auto event = window.pollEvent())
    {
        if (const auto *closed = event->getIf<sf::Event::Closed>())
        {
            window.close();
        }

        if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>() || const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
        {
            if (keyPressed->code == sf::Keyboard::Key::Space && !gameOver)
            {
                sf::Vector2f forward = ship.getForwardVector();
                float spawnDistance = 20.0f;
                float spawnX = ship.position.x + forward.x * spawnDistance;
                float spawnY = ship.position.y + forward.y * spawnDistance;

                bullets.push_back(std::make_unique<Bullet>(
                    spawnX, spawnY, forward, 400.0f));
            }

            if (keyPressed->code == sf::Keyboard::Key::R && gameOver)
            {
                restart();
            }
        }
    }
}

void Game::update(float deltaTime)
{
    if (gameOver)
    {
        particleSystem.update(deltaTime);
        particleSystem.cleanup();
        return;
    }

    ship.updateWithMouse(deltaTime, window);

    for (auto &bullet : bullets)
        bullet->update(deltaTime);

    for (auto &asteroid : asteroids)
        asteroid->update(deltaTime);

    checkCollisions();
    cleanupDeadObjects();

    // Update particle system (always)
    particleSystem.update(deltaTime);
    particleSystem.cleanup();

    // Respawn new wave when cleared
    if (asteroids.empty())
    {
        int newCount = 4 + score / 100;
        spawnAsteroids(newCount);
    }
}

void Game::checkCollisions()
{
    std::vector<std::unique_ptr<Asteroid>> newAsteroids;

    // Bullet–asteroid collisions
    for (auto &bullet : bullets)
    {
        if (!bullet->alive)
            continue;

        for (auto &asteroid : asteroids)
        {
            if (!asteroid->alive)
                continue;

            if (bullet->collidesWith(*asteroid))
            {
                bullet->alive = false;
                asteroid->alive = false;

                // Split asteroid into smaller pieces
                auto pieces = asteroid->split();
                for (auto &piece : pieces)
                {
                    newAsteroids.push_back(std::move(piece));
                }

                // Explosion color and size by asteroid size
                sf::Color explosionColor;
                int particleCount = 0;

                switch (asteroid->getSize())
                {
                case 2: // large
                    explosionColor = sf::Color::Red;
                    particleCount = 30;
                    break;
                case 1:                                      // medium
                    explosionColor = sf::Color(255, 165, 0); // orange
                    particleCount = 20;
                    break;
                case 0: // small
                    explosionColor = sf::Color::Yellow;
                    particleCount = 15;
                    break;
                }

                particleSystem.createExplosion(
                    asteroid->position.x,
                    asteroid->position.y,
                    explosionColor,
                    particleCount);

                score += (asteroid->getSize() + 1) * 10;
                break; // bullet hits only one asteroid
            }
        }
    }

    for (auto &newAsteroid : newAsteroids)
    {
        asteroids.push_back(std::move(newAsteroid));
    }

    // Ship–asteroid collisions
    for (auto &asteroid : asteroids)
    {
        if (asteroid->alive && ship.collidesWith(*asteroid))
        {
            gameOver = true;

            // Big red explosion for ship death
            particleSystem.createExplosion(
                ship.position.x,
                ship.position.y,
                sf::Color::Red,
                50);
            break;
        }
    }
}

void Game::cleanupDeadObjects()
{
    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(),
                       [](const auto &b)
                       { return !b->alive; }),
        bullets.end());

    asteroids.erase(
        std::remove_if(asteroids.begin(), asteroids.end(),
                       [](const auto &a)
                       { return !a->alive; }),
        asteroids.end());
}

void Game::spawnAsteroids(int count)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> xDist(0, SCREEN_WIDTH);
    std::uniform_real_distribution<> yDist(0, SCREEN_HEIGHT);

    for (int i = 0; i < count; ++i)
    {
        float x = static_cast<float>(xDist(gen));
        float y = static_cast<float>(yDist(gen));

        float dx = x - ship.position.x;
        float dy = y - ship.position.y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist < 100)
        {
            --i;
            continue;
        }

        asteroids.push_back(std::make_unique<Asteroid>(x, y, 2));
    }
}

void Game::render()
{
    window.clear(sf::Color::Black);

    // draw game objects
    ship.draw(window);

    for (auto &bullet : bullets)
        bullet->draw(window);

    for (auto &asteroid : asteroids)
        asteroid->draw(window);

    // draw particles (always last for blending)
    particleSystem.draw(window);

    window.display();
}

void Game::restart()
{
    ship = Ship(SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f);
    bullets.clear();
    asteroids.clear();
    particleSystem = ParticleSystem(); // reset system
    score = 0;
    gameOver = false;
    spawnAsteroids(4);
}

void Game::run()
{
    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();
        handleEvents();
        update(deltaTime);
        render();
    }
}