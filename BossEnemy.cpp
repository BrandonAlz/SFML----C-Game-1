#include "BossEnemy.hpp"
#include "ResourceManager.hpp"
#include <cmath>
#include <algorithm>
#include <iostream>

BossEnemy::BossEnemy(float x, float y)
    : EnemyShip(400.f)
    , movementTimer(0.f)
    , moveSpeed(0.f)
    , phase(1)
    , phaseTimer(0.f)
    , direction(1)
    , isChargingLaser(false)
    , isFiringLaser(false)
    , laserChargeTime(2.0f)
    , laserFireTime(1.5f)
    , laserCooldown(8.0f)
    , laserTimer(5.0f)
    , currentFrame(0)
    , animationTimer(0.f)
    , ramSpawnTimer(0.f)
    , ramSpawnCooldown(4.0f)
    , leftShoulderOffset(-350.f, 180.f)
    , rightShoulderOffset(350.f, 180.f)
{
    ResourceManager* rm = ResourceManager::getInstance();
    sprite.setTexture(rm->getTexture("BossEnemy"));

    sf::Vector2u textureSize = rm->getTexture("BossEnemy").getSize();

    float desiredWidth = 800.f;
    float maxHeight = 250.f;

    float scaleX = desiredWidth / textureSize.x;
    float scaleY = maxHeight / textureSize.y;

    float scale = std::min(scaleX, scaleY);

    sprite.setScale(scale, scale);

    std::cout << "Boss scaled to: " << scale << " (Final size: "
        << textureSize.x * scale << "x" << textureSize.y * scale << ")" << std::endl;

    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2.f, 0.f);

    setPosition(x, y);

    shootCooldown = 1.0f;

    laserBeam.setSize(sf::Vector2f(120.f, 650.f));
    laserBeam.setFillColor(sf::Color(255, 0, 0, 220));
    laserBeam.setOutlineColor(sf::Color(255, 255, 0, 255));
    laserBeam.setOutlineThickness(3.f);
    laserBeam.setOrigin(60.f, 0.f);

    std::cout << "BOSS HAS ARRIVED! Health: " << health << std::endl;
}

sf::FloatRect BossEnemy::getBounds() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();

    float shrinkX = bounds.width * 0.1f;
    float shrinkY = bounds.height * 0.1f;

    return sf::FloatRect(
        bounds.left + shrinkX,
        bounds.top + shrinkY,
        bounds.width - (shrinkX * 2),
        bounds.height - (shrinkY * 2)
    );
}

void BossEnemy::update(float dt) {
    movementTimer += dt;
    phaseTimer += dt;
    ramSpawnTimer += dt;

    if (shootTimer > 0.f) {
        shootTimer -= dt;
    }

    updatePhase();
    updateLaserAttack(dt);

    // Simple left-right movement between two points
    if (!isChargingLaser && !isFiringLaser) {
        float leftBound = 290.f;
        float rightBound = 510.f;
        float speed;

        switch (phase) {
        case 1:
            speed = 80.f;
            break;
        case 2:
            speed = 120.f;
            shootCooldown = 0.8f;
            break;
        case 3:
            speed = 160.f;
            shootCooldown = 0.5f;
            ramSpawnCooldown = 3.0f;
            break;
        }

        
        sf::Vector2f pos = getPosition();
        pos.x += direction * speed * dt;

        
        if (pos.x < leftBound) {
            pos.x = leftBound;
            direction = 1;
            std::cout << "Boss reversing at LEFT" << std::endl;
        }
        if (pos.x > rightBound) {
            pos.x = rightBound;
            direction = -1;
            std::cout << "Boss reversing at RIGHT" << std::endl;
        }

        setPosition(pos.x, pos.y);
    }

    
    if (isFiringLaser) {
        sf::FloatRect bounds = sprite.getGlobalBounds();
        laserBeam.setPosition(bounds.left + (bounds.width * 0.5f), bounds.top + (bounds.height * 0.88f));
    }
}

void BossEnemy::updatePhase() {
    float healthPercent = health / maxHealth;
    int newPhase = phase;

    if (healthPercent <= 0.33f) {
        newPhase = 3;
    }
    else if (healthPercent <= 0.66f) {
        newPhase = 2;
    }

    if (newPhase != phase) {
        phase = newPhase;
        std::cout << "BOSS PHASE " << phase << "!" << std::endl;
    }
}

void BossEnemy::updateLaserAttack(float dt) {
    laserTimer -= dt;

    if (!isChargingLaser && !isFiringLaser && laserTimer <= 0.f) {
        isChargingLaser = true;
        animationTimer = laserChargeTime;
        std::cout << "BOSS IS CHARGING LASER!" << std::endl;
    }

    if (isChargingLaser) {
        animationTimer -= dt;

        float pulse = std::sin(animationTimer * 10.f);
        sprite.setColor(sf::Color(255, 255 - (int)(pulse * 100), 255 - (int)(pulse * 100)));

        if (animationTimer <= 0.f) {
            isChargingLaser = false;
            isFiringLaser = true;
            animationTimer = laserFireTime;
            std::cout << "BOSS FIRES LASER!!!" << std::endl;

            sf::FloatRect bounds = sprite.getGlobalBounds();
            float laserX = bounds.left + (bounds.width * 0.5f);
            float laserY = bounds.top + (bounds.height * 0.88f);

            laserBeam.setPosition(laserX, laserY);

            std::cout << "Laser at: " << laserX << ", " << laserY << std::endl;
        }
    }

    if (isFiringLaser) {
        animationTimer -= dt;

        if (animationTimer <= 0.f) {
            isFiringLaser = false;
            laserTimer = laserCooldown;
            sprite.setColor(sf::Color::White);
            std::cout << "Laser complete." << std::endl;
        }
    }
}

void BossEnemy::render(sf::RenderWindow& window) {
    
    if (isFiringLaser) {
        window.draw(laserBeam);
    }

    
    window.draw(sprite);
}

bool BossEnemy::shouldSpawnRamEnemy() {
    if (ramSpawnTimer >= ramSpawnCooldown) {
        ramSpawnTimer = 0.f;
        return true;
    }
    return false;
}

sf::Vector2f BossEnemy::getLeftShoulderPosition() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();

    float shoulderX = bounds.left + (bounds.width * 0.25f);
    float shoulderY = bounds.top + (bounds.height * 0.45f);

    return sf::Vector2f(shoulderX, shoulderY);
}

sf::Vector2f BossEnemy::getRightShoulderPosition() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();

    float shoulderX = bounds.left + (bounds.width * 0.75f);
    float shoulderY = bounds.top + (bounds.height * 0.45f);

    return sf::Vector2f(shoulderX, shoulderY);
}