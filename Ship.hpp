#ifndef SHIP_HPP
#define SHIP_HPP

#include <SFML/Graphics.hpp>

class Ship {
protected:
    sf::Sprite sprite;
    sf::Vector2f velocity;
    float health;
    float maxHealth;

public:
    Ship(float hp);
    virtual ~Ship() {}

    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window);

    virtual sf::FloatRect getBounds() const;  
    sf::Vector2f getPosition() const;
    void setPosition(float x, float y);
    void setPosition(sf::Vector2f pos);

    void takeDamage(float damage);
    bool isAlive() const;
    float getHealth() const { return health; }
    float getMaxHealth() const { return maxHealth; }
};

#endif