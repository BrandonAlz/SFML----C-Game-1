#include "Ship.hpp"

Ship::Ship(float hp)
    : health(hp)
    , maxHealth(hp)
    , velocity(0.f, 0.f)
{
}

void Ship::render(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect Ship::getBounds() const {
    return sprite.getGlobalBounds();
}

sf::Vector2f Ship::getPosition() const {
    return sprite.getPosition();
}

void Ship::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

void Ship::setPosition(sf::Vector2f pos) {
    sprite.setPosition(pos);
}

void Ship::takeDamage(float damage) {
    health -= damage;
    if (health < 0) health = 0;
}

bool Ship::isAlive() const {
    return health > 0;
}