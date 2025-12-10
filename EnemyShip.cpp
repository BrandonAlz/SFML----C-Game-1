#include "EnemyShip.hpp"

EnemyShip::EnemyShip(float hp)
    : Ship(hp)
    , shootCooldown(2.0f)  // Shoot every 2 seconds
    , shootTimer(0.f)
{
}

Bullet* EnemyShip::shoot() {
    if (shootTimer <= 0.f) {
        shootTimer = shootCooldown;
        return new Bullet(getPosition(), getBulletType());
    }
    return nullptr;
}