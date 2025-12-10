#ifndef SHOOTERENEMY_HPP
#define SHOOTERENEMY_HPP

#include "EnemyShip.hpp"

class ShooterEnemy : public EnemyShip {
private:
    float movementTimer;
    float movementSpeed;
    int direction;  

public:
    ShooterEnemy(float x, float y);

    void update(float dt) override;
};

#endif

