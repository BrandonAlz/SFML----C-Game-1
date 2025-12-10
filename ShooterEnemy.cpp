#include "ShooterEnemy.hpp"
#include "ResourceManager.hpp"
#include <cmath>

ShooterEnemy::ShooterEnemy(float x, float y)
    : EnemyShip(30.f)  // health
    , movementTimer(0.f)
    , movementSpeed(100.f)
    , direction(1)
{
    // Load enemy sprite
    ResourceManager* rm = ResourceManager::getInstance();
    sprite.setTexture(rm->getTexture("ShooterEnemy"));
    sprite.setScale(0.05f, 0.05f);

    
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    setPosition(x, y);
}

void ShooterEnemy::update(float dt) {
    // Decrease shoot timer
    if (shootTimer > 0.f) {
        shootTimer -= dt;
    }

    // Simple side-to-side movement
    movementTimer += dt;

    // Move in a sine wave pattern
    velocity.x = std::sin(movementTimer * 2.f) * movementSpeed;

    sprite.move(velocity * dt);

   //spawn on upper screen
    sf::Vector2f pos = getPosition();
    if (pos.x < 50.f) pos.x = 50.f;
    if (pos.x > 750.f) pos.x = 750.f;
    setPosition(pos);
}