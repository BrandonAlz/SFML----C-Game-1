#include "Star.hpp"

Star::Star(float x, float y, float size, float spd)
    : speed(spd)
{
    shape.setRadius(size);
    shape.setFillColor(sf::Color::White);
    shape.setPosition(x, y);
}

void Star::update(float dt) {
    shape.move(0.f, speed * dt);
}

void Star::render(sf::RenderWindow& window) {
    window.draw(shape);
}

bool Star::isOffScreen() const {
    return shape.getPosition().y > 650.f;
}

//Honestly, stars made the biggest visual difference in my opinion