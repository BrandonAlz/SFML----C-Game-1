#ifndef LEVEL_HPP
#define LEVEL_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include "EnemyShip.hpp"
#include "ShooterEnemy.hpp"
#include "RamEnemy.hpp"
#include "BossEnemy.hpp"

class Level {
private:
    int levelNumber;
    int currentWave;
    int totalWaves;
    float spawnTimer;
    float spawnDelay;
    bool levelComplete;

    int shootersToSpawn;
    int rammersToSpawn;
    int shootersSpawned;
    int rammersSpawned;
    bool bossSpawned;  

public:
    Level(int levelNum);

    void update(float dt, std::vector<EnemyShip*>& enemies);
    bool isComplete() const { return levelComplete; }
    int getLevelNumber() const { return levelNumber; }
    int getCurrentWave() const { return currentWave; }
    bool isBossLevel() const { return levelNumber == 5; }

    void spawnWave();
    void checkWaveComplete(const std::vector<EnemyShip*>& enemies);
};

#endif