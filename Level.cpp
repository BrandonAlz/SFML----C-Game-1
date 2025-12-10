#include "Level.hpp"
#include <cstdlib>
#include <iostream>
#include "BossEnemy.hpp"

Level::Level(int levelNum)
    : levelNumber(levelNum)
    , currentWave(1)
    , totalWaves(3)
    , spawnTimer(0.f)
    , spawnDelay(2.f)
    , levelComplete(false)
    , shootersSpawned(0)
    , rammersSpawned(0)
    , bossSpawned(false)
{
    // Scale difficulty based on level number
    switch (levelNumber) {
    case 1:
        shootersToSpawn = 3;
        rammersToSpawn = 1;
        break;
    case 2:
        shootersToSpawn = 4;
        rammersToSpawn = 2;
        break;
    case 3:
        shootersToSpawn = 5;
        rammersToSpawn = 3;
        break;
    case 4:
        shootersToSpawn = 6;
        rammersToSpawn = 4;
        break;
    case 5:  // BOSS LEVEL
        shootersToSpawn = 0;  // No regular enemies
        rammersToSpawn = 0;
        totalWaves = 1;  // Just one boss fight
        std::cout << "=== BOSS LEVEL ===" << std::endl;
        break;
    default:
        shootersToSpawn = 3;
        rammersToSpawn = 1;
    }

    std::cout << "Level " << levelNumber << " started! Waves: " << totalWaves << std::endl;
}

void Level::update(float dt, std::vector<EnemyShip*>& enemies) {
    if (levelComplete) return;

    // BOSS LEVEL LOGIC 
    if (levelNumber == 5) {
        if (!bossSpawned) {
            
            enemies.push_back(new BossEnemy(400.f, 0.f));  
            bossSpawned = true;
            std::cout << "BOSS SPAWNED!" << std::endl;
        }

        
        bool bossAlive = false;
        for (EnemyShip* enemy : enemies) {
            if (dynamic_cast<BossEnemy*>(enemy) != nullptr) {
                bossAlive = true;
                break;
            }
        }

       
        if (!bossAlive && bossSpawned) {
            levelComplete = true;
            std::cout << "BOSS DEFEATED! YOU WIN!" << std::endl;
        }

        return;  
    }

    // REGULAR LEVEL LOGIC (Levels 1-4)
    spawnTimer += dt;

    if (spawnTimer >= spawnDelay) {
        spawnTimer = 0.f;

        if (shootersSpawned < shootersToSpawn) {
            float x = 100.f + (rand() % 600);
            float y = 100.f;
            enemies.push_back(new ShooterEnemy(x, y));
            shootersSpawned++;
            std::cout << "ShooterEnemy spawned! (" << shootersSpawned << "/" << shootersToSpawn << ")" << std::endl;
        }
        else if (rammersSpawned < rammersToSpawn) {
            float x = 100.f + (rand() % 600);
            float y = 100.f;
            enemies.push_back(new RamEnemy(x, y));
            rammersSpawned++;
            std::cout << "RamEnemy spawned! (" << rammersSpawned << "/" << rammersToSpawn << ")" << std::endl;
        }
    }

    checkWaveComplete(enemies);
}

void Level::spawnWave() {
    // Reset spawn counters for new wave
    shootersSpawned = 0;
    rammersSpawned = 0;
    spawnTimer = 0.f;

    std::cout << "Wave " << currentWave << "/" << totalWaves << " starting!" << std::endl;
}

void Level::checkWaveComplete(const std::vector<EnemyShip*>& enemies) {
    
    if (levelNumber == 5) return;

   
    bool allSpawned = (shootersSpawned >= shootersToSpawn && rammersSpawned >= rammersToSpawn);
    bool allDead = enemies.empty();

    if (allSpawned && allDead) {
        currentWave++;

        if (currentWave > totalWaves) {
            
            levelComplete = true;
            std::cout << "LEVEL " << levelNumber << " COMPLETE!" << std::endl;
        }
        else {
            // Start next wave
            std::cout << "Wave complete! Next wave starting..." << std::endl;
            spawnWave();
        }
    }
}