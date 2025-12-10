#ifndef PLAYERSHIP_HPP
#define PLAYERSHIP_HPP

#include "Ship.hpp"
#include "Bullet.hpp"
#include <vector>

class PlayerShip : public Ship {
private:
    float moveSpeed;
    float shootCooldown;
    float shootTimer;

    enum PlayerState { NEUTRAL, MOVING_LEFT, MOVING_RIGHT };
    PlayerState currentState;

public:
    PlayerShip(float x, float y);

    
    void update(float dt) override;

    // Player-specific methods
    void moveLeft(float dt);
    void moveRight(float dt);
    void stopMoving();
    Bullet* shoot();  

    void clampToScreen(float screenWidth);
};

#endif