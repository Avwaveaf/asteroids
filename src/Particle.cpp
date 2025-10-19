#include "Particle.h"
#include <random>
#include <cmath>
#include <cstdint>

Particle::Particle(float x, float y, sf::Vector2f vel, sf::Color col, float life, float sz)
    : position(x, y), velocity(vel), color(col), lifetime(life), maxLifetime(life), size(sz), alive(true)
{
}

void Particle::update(float deltaTime)
{
    // Move particle
    position += velocity * deltaTime;

    // Apply gravity/drag
    velocity *= 0.98f;

    // Decrease lifetime
    lifetime -= deltaTime;

    if (lifetime <= 0)
    {
        alive = false;
    }

    // Fade out as lifetime decreases
    float alpha = (lifetime / maxLifetime) * 255.0f;
    color.a = static_cast<std::uint8_t>(alpha);
}

void Particle::draw(sf::RenderWindow &window)
{
    sf::CircleShape shape(size);
    shape.setPosition(position);
    shape.setFillColor(color);
    shape.setOrigin(sf::Vector2f(size, size));
    window.draw(shape);
}

void ParticleSystem::createExplosion(float x, float y, sf::Color color, int particleCount)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> angleDist(0, 2 * PI);
    std::uniform_real_distribution<> speedDist(50, 200);
    std::uniform_real_distribution<> lifeDist(0.5f, 1.5f);
    std::uniform_real_distribution<> sizeDist(2.0f, 5.0f);

    for (int i = 0; i < particleCount; i++)
    {
        float angle = angleDist(gen);
        float speed = speedDist(gen);
        float life = lifeDist(gen);
        float size = sizeDist(gen);

        sf::Vector2f velocity(
            std::cos(angle) * speed,
            std::sin(angle) * speed);

        particles.emplace_back(x, y, velocity, color, life, size);
    }
}

void ParticleSystem::update(float deltaTime)
{
    for (auto &particle : particles)
    {
        particle.update(deltaTime);
    }
}

void ParticleSystem::draw(sf::RenderWindow &window)
{
    for (auto &particle : particles)
    {
        if (particle.alive)
        {
            particle.draw(window);
        }
    }
}

void ParticleSystem::cleanup()
{
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
                       [](const Particle &p)
                       { return !p.alive; }),
        particles.end());
}