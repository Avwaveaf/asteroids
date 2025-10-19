#include "Ship.h"
#include <cmath>

Ship::Ship(float x, float y)
    : GameObject(x, y, 15) // Call parent constructor, radius = 15
      ,
      acceleration(200.0f), rotationSpeed(200.0f), maxSpeed(300.0f)
{
    // Create triangular ship shape
    shape.setPointCount(3);
    shape.setPoint(0, sf::Vector2f(15, 0));    // Front point
    shape.setPoint(1, sf::Vector2f(-10, -10)); // Back left
    shape.setPoint(2, sf::Vector2f(-10, 10));  // Back right

    // Make it hollow with white outline
    shape.setFillColor(sf::Color::Transparent);
    shape.setOutlineColor(sf::Color::White);
    shape.setOutlineThickness(2);
    shape.setOrigin(sf::Vector2f(0, 0));
}

void Ship::handleInput(float deltaTime)
{
    // SFML 3.0: Use sf::Keyboard::Key:: prefix
    // Rotate left (A key)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        rotation -= rotationSpeed * deltaTime;
    }

    // Rotate right (D key)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        rotation += rotationSpeed * deltaTime;
    }

    // Thrust forward (W key)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        // Convert rotation to radians (math functions use radians)
        float radians = rotation * PI / 180.0f;

        // Calculate force in x and y directions
        // cos(angle) gives x component, sin(angle) gives y component
        float forceX = std::cos(radians) * acceleration * deltaTime;
        float forceY = std::sin(radians) * acceleration * deltaTime;

        // Add force to velocity
        velocity.x += forceX;
        velocity.y += forceY;

        // Limit maximum speed (Pythagoras theorem for speed magnitude)
        float currentSpeed = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);
        if (currentSpeed > maxSpeed)
        {
            // Normalize velocity and scale to maxSpeed
            velocity.x = (velocity.x / currentSpeed) * maxSpeed;
            velocity.y = (velocity.y / currentSpeed) * maxSpeed;
        }
    }

    // Apply friction/drag (multiplying by 0.99 gradually slows ship down)
    velocity *= 0.99f;
}

void Ship::aimAtMouse(const sf::RenderWindow &window)
{
    // Get mouse position in window
    sf::Vector2i mousePixelPos = sf::Mouse::getPosition(window);
    sf::Vector2f mousePos(static_cast<float>(mousePixelPos.x),
                          static_cast<float>(mousePixelPos.y));

    // Calculate angle from ship to mouse
    float dx = mousePos.x - position.x;
    float dy = mousePos.y - position.y;

    // atan2 returns angle in radians, convert to degrees
    rotation = std::atan2(dy, dx) * 180.0f / PI;
}

void Ship::update(float deltaTime)
{
    // Handle input first
    handleInput(deltaTime);

    // Call parent class update (handles movement and wrapping)
    GameObject::update(deltaTime);
}

void Ship::updateWithMouse(float deltaTime, const sf::RenderWindow &window)
{
    handleInput(deltaTime);
    aimAtMouse(window);
    GameObject::update(deltaTime);
}

void Ship::draw(sf::RenderWindow &window)
{
    // Update shape position and rotation to match game object
    shape.setPosition(position);
    shape.setRotation(sf::degrees(rotation)); // SFML 3.0: Use sf::degrees()

    // Draw to window
    window.draw(shape);
}

sf::Vector2f Ship::getForwardVector() const
{
    // Calculate normalized direction vector ship is facing
    float radians = rotation * PI / 180.0f;
    return sf::Vector2f(std::cos(radians), std::sin(radians));
}