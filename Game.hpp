#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include "ResourceManager.hpp"
#include "Bullet.hpp"
#include "PlayerShip.hpp"
#include "ShooterEnemy.hpp"
#include "RamEnemy.hpp"
#include "Level.hpp"
#include "BossEnemy.hpp"
#include "Star.hpp"
#include "GameState.hpp"  

class Game {
private:
    sf::RenderWindow window;
    sf::Clock deltaClock;
    bool isRunning;
    GameState currentState; 
    GameState previousState;

    PlayerShip* player;
    std::vector<EnemyShip*> enemies;
    std::vector<Bullet*> bullets;
    std::vector<Star*> stars;

	//Level management
    Level* currentLevel;
    int currentLevelNumber;
    sf::Text levelTransitionText;
    sf::Text levelSubText;
    sf::Text skipTransitionText;
    float transitionTimer;
    float transitionDuration;

    bool bossLaserHitPlayer;

    float starSpawnTimer;

    // UI elements
    sf::RectangleShape healthBarBackground;
    sf::RectangleShape healthBarRed;
    sf::RectangleShape healthBarGreen;
    sf::Font uiFont;
    sf::Text waveText;
    sf::Text gameOverText;

    // Menu elements
    sf::Text titleText;
    sf::Text playText;
    sf::Text controlsText;
    sf::Text quitText;
    int selectedMenuItem;

    // Controls screen
    sf::Text controlsTitle;
    sf::Text controlsInstructions;
    sf::Text backText;

    // Victory screen
    sf::Text victoryText;
    sf::Text victorySubText;

    void processEvents();
    void update(float dt);
    void render();

    void processMenuInput(sf::Event& event);
    void processPlayingInput(sf::Event& event);
    void processGameOverInput(sf::Event& event);
    void processVictoryInput(sf::Event& event);
    void processControlsInput(sf::Event& event);
    void processTransitionInput(sf::Event& event);


    void updateMenu(float dt);
    void updatePlaying(float dt);
    void updateGameOver(float dt);
    void updateTransition(float dt);

    void renderMenu();
    void renderPlaying();
    void renderGameOver();
    void renderVictory();
    void renderControls();
    void renderTransition();

    void checkCollisions();

    void startLevel(int levelNum);
    void nextLevel();
    void resetGame();

    void spawnStars();

    void updateUI();
    void renderUI();

public:
    Game();
    ~Game();

    void run();
};

#endif