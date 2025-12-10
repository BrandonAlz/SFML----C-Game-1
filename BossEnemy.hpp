#ifndef BOSSENEMY_HPP
#define BOSSENEMY_HPP

#include "EnemyShip.hpp"
#include <SFML/Graphics.hpp>

class BossEnemy : public EnemyShip {
private:
    float movementTimer;
    float moveSpeed;
    int phase;
    float phaseTimer;
    int direction;

    bool isChargingLaser;
    bool isFiringLaser;
    float laserChargeTime;
    float laserFireTime;
    float laserCooldown;
    float laserTimer;
    sf::RectangleShape laserBeam;

    int currentFrame;
    float animationTimer;

    float ramSpawnTimer;
    float ramSpawnCooldown;

    sf::Vector2f leftShoulderOffset;
    sf::Vector2f rightShoulderOffset;

public:
    BossEnemy(float x, float y);

    void update(float dt) override;
    void render(sf::RenderWindow& window) override;
    BulletType getBulletType() const override { return BulletType::BOSS; }

    bool isLaserActive() const { return isFiringLaser; }
    sf::FloatRect getLaserBounds() const { return laserBeam.getGlobalBounds(); }
    bool shouldSpawnRamEnemy();

    sf::Vector2f getLeftShoulderPosition() const;
    sf::Vector2f getRightShoulderPosition() const;

    sf::FloatRect getBounds() const override; 

private:
    void updatePhase();
    void updateLaserAttack(float dt);
};

#endif