#ifndef STAR_HPP
#define STAR_HPP

#include <SFML/Graphics.hpp>

class Star {
private:
    sf::CircleShape shape;
    float speed;

public:
    Star(float x, float y, float size, float spd);

    void update(float dt);
    void render(sf::RenderWindow& window);

    bool isOffScreen() const;
    float getY() const { return shape.getPosition().y; }
};

#endif