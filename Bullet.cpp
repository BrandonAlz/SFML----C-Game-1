#include "Bullet.hpp"
#include "ResourceManager.hpp"

Bullet::Bullet(sf::Vector2f position, BulletType bulletType)
    : type(bulletType)
{
    ResourceManager* rm = ResourceManager::getInstance();

    
    switch (type) {
    case BulletType::PLAYER:
        sprite.setTexture(rm->getTexture("bullet_player"));
        velocity = sf::Vector2f(0.f, -500.f);  // Move upward
        sprite.setScale(0.05f, 0.05f);
        break;

    case BulletType::ENEMY:
        sprite.setTexture(rm->getTexture("bullet_enemy"));
        velocity = sf::Vector2f(0.f, 400.f);  // Move downward
        sprite.setScale(0.05f, 0.05f);
        break;

    case BulletType::BOSS:
        sprite.setTexture(rm->getTexture("bullet_boss"));
        velocity = sf::Vector2f(0.f, 650.f);  // Move downward faster
		sprite.setScale(0.08f, 0.10f);  // Boss bullets slightly bigger, should be harder to dodge, stay in middle of boss if finding too hard to dodge
        break;
    }

    
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    sprite.setPosition(position);
}

void Bullet::update(float dt) {
    sprite.move(velocity * dt);
}

void Bullet::render(sf::RenderWindow& window) {
    window.draw(sprite);
}

bool Bullet::isOffScreen(float windowHeight) {
    float y = sprite.getPosition().y;
    return (y < -20.f || y > windowHeight + 20.f);
}

sf::FloatRect Bullet::getBounds() const {
    return sprite.getGlobalBounds();
}