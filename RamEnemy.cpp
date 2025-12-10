#include "RamEnemy.hpp"
#include "ResourceManager.hpp"
#include <cmath>

RamEnemy::RamEnemy(float x, float y)
    : EnemyShip(20.f)
    , moveSpeed(140.f)
    , updateTargetTimer(0.f)
    , targetPosition(x, y + 100.f)
{
    ResourceManager* rm = ResourceManager::getInstance();
    sprite.setTexture(rm->getTexture("RamEnemy"));
    sprite.setScale(0.05f, 0.05f);

    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    setPosition(x, y);
}

RamEnemy::RamEnemy(float x, float y, float scale)
    : EnemyShip(15.f)
    , moveSpeed(160.f)
    , updateTargetTimer(0.f)
    , targetPosition(x, y + 100.f)
{
    ResourceManager* rm = ResourceManager::getInstance();
    sprite.setTexture(rm->getTexture("RamEnemy"));
    sprite.setScale(scale, scale);

    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    setPosition(x, y);
}

void RamEnemy::update(float dt) {
    updateTargetTimer += dt;

    sf::Vector2f currentPos = getPosition();
    sf::Vector2f direction = targetPosition - currentPos;

    if (direction.y < 80.f) {
        direction.y = 80.f;
    }

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length > 0) {
        direction /= length;
        velocity = direction * moveSpeed;
    }

    sprite.move(velocity * dt);
}

void RamEnemy::setTarget(sf::Vector2f target) {
    if (updateTargetTimer >= 0.8f) {
        targetPosition = sf::Vector2f(target.x, target.y + 100.f);
        updateTargetTimer = 0.f;
    }
}