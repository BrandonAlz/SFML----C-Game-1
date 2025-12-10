#include "PlayerShip.hpp"
#include "ResourceManager.hpp"
#include <SFML/Window/Keyboard.hpp>

PlayerShip::PlayerShip(float x, float y)
    : Ship(100.f)  // health
    , moveSpeed(300.f)
    , shootCooldown(0.3f)
    , shootTimer(0.f)
    , currentState(NEUTRAL)
{
    // Load textures and setup sprite
    ResourceManager* rm = ResourceManager::getInstance();
    sprite.setTexture(rm->getTexture("PlayerShipNeutral"));
    sprite.setScale(0.05f, 0.05f);

   
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    setPosition(x, y);
}

void PlayerShip::update(float dt) {
    // Decrease shoot timer
    if (shootTimer > 0.f) {
        shootTimer -= dt;
    }

    // Reset to neutral if not moving
    ResourceManager* rm = ResourceManager::getInstance();
    if (currentState != NEUTRAL && velocity.x == 0.f) {
        currentState = NEUTRAL;
        sprite.setTexture(rm->getTexture("PlayerShipNeutral"));
    }

    sprite.move(velocity * dt);
    velocity = sf::Vector2f(0.f, 0.f);  
}

void PlayerShip::moveLeft(float dt) {
    velocity.x = -moveSpeed;
    currentState = MOVING_LEFT;
    ResourceManager* rm = ResourceManager::getInstance();
    sprite.setTexture(rm->getTexture("PlayerShipLeft"));
}

void PlayerShip::moveRight(float dt) {
    velocity.x = moveSpeed;
    currentState = MOVING_RIGHT;
    ResourceManager* rm = ResourceManager::getInstance();
    sprite.setTexture(rm->getTexture("PlayerShipRight"));
}

void PlayerShip::stopMoving() {
    velocity.x = 0.f;
}

Bullet* PlayerShip::shoot() {
    if (shootTimer <= 0.f) {
        shootTimer = shootCooldown;
        std::cout << "Player shooting!" << std::endl;  // DEBUG
        return new Bullet(getPosition(), BulletType::PLAYER);
    }
    return nullptr;
}

void PlayerShip::clampToScreen(float screenWidth) {
    sf::Vector2f pos = getPosition();
    float halfWidth = sprite.getGlobalBounds().width / 2.f;

    if (pos.x < halfWidth) {
        pos.x = halfWidth;
    }
    if (pos.x > screenWidth - halfWidth) {
        pos.x = screenWidth - halfWidth;
    }

    setPosition(pos);
}