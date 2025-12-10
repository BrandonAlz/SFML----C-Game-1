#ifndef BULLET_HPP
#define BULLET_HPP

#include <SFML/Graphics.hpp>

enum class BulletType {
    PLAYER,
    ENEMY,
    BOSS
};

class Bullet {
private:
    sf::Sprite sprite;
    sf::Vector2f velocity;
    BulletType type;

public:
    Bullet(sf::Vector2f position, BulletType bulletType);

    void update(float dt);
    void render(sf::RenderWindow& window);

    bool isOffScreen(float windowHeight);
    sf::FloatRect getBounds() const;
    BulletType getType() const { return type; }
    bool isFromPlayer() const { return type == BulletType::PLAYER; }
};

#endif