#ifndef ENEMYSHIP_HPP
#define ENEMYSHIP_HPP

#include "Ship.hpp"
#include "Bullet.hpp"

class EnemyShip : public Ship {
protected:
    float shootCooldown;
    float shootTimer;

public:
    EnemyShip(float hp);
    virtual ~EnemyShip() {}

    
    virtual void update(float dt) = 0;

    // Common enemy behavior
    virtual Bullet* shoot();
    virtual BulletType getBulletType() const { return BulletType::ENEMY; }
};

#endif