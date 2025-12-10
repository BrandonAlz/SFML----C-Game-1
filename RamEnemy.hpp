#ifndef RAMENEMY_HPP
#define RAMENEMY_HPP

#include "EnemyShip.hpp"

class RamEnemy : public EnemyShip {
private:
    sf::Vector2f targetPosition;
    float moveSpeed;
    float updateTargetTimer;

public:
    RamEnemy(float x, float y);
    RamEnemy(float x, float y, float scale);  // For boss-spawned rams

    void update(float dt) override;
    void setTarget(sf::Vector2f target);

    Bullet* shoot() override { return nullptr; }
};

#endif