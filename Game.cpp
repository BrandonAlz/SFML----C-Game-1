#include "Game.hpp"
#include "BossEnemy.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

Game::Game()
    : window(sf::VideoMode(800, 600), "Space Invaders - FinalProjectGame")
    , isRunning(true)
    , currentState(GameState::MENU)
    , previousState(GameState::MENU)
    , player(nullptr)
    , currentLevel(nullptr)
    , currentLevelNumber(0)
    , bossLaserHitPlayer(false)
    , starSpawnTimer(0.f)
    , selectedMenuItem(0)
    , transitionTimer(0.f)
    , transitionDuration(2.5f)
{
    srand(static_cast<unsigned>(time(0)));

    window.setFramerateLimit(60);

    std::cout << "Loading textures..." << std::endl;

    // Load all textures
    ResourceManager* rm = ResourceManager::getInstance();

    rm->loadTexture("PlayerShipNeutral", "assets/PlayerShipNeutral.png");
    rm->loadTexture("PlayerShipLeft", "assets/PlayerShipLeft.png");
    rm->loadTexture("PlayerShipRight", "assets/PlayerShipRight.png");
    rm->loadTexture("bullet_player", "assets/PlayerBullet.png");
    rm->loadTexture("bullet_enemy", "assets/EnemyBullet.png");
    rm->loadTexture("bullet_boss", "assets/BossBullet.png");
    rm->loadTexture("ShooterEnemy", "assets/OrbEnemy.png");
    rm->loadTexture("RamEnemy", "assets/RamEnemy.png");
	rm->loadTexture("BossEnemy", "assets/BossEnemy.png");

    uiFont.loadFromFile("assets/ARCADE_N.TTF");


    // Spawn initial stars
    for (int i = 0; i < 100; i++) {
        float x = static_cast<float>(rand() % 800);
        float y = static_cast<float>(rand() % 600);
        float size = 1.f + static_cast<float>(rand() % 2);
        float speed = 20.f + static_cast<float>(rand() % 40);
        stars.push_back(new Star(x, y, size, speed));
    }

    // Setup UI - Health bar
    healthBarBackground.setSize(sf::Vector2f(52.f, 7.f));
    healthBarBackground.setFillColor(sf::Color(50, 50, 50));
    healthBarBackground.setOutlineColor(sf::Color::White);
    healthBarBackground.setOutlineThickness(1.f);

    healthBarRed.setSize(sf::Vector2f(50.f, 5.f));
    healthBarRed.setFillColor(sf::Color::Red);

    healthBarGreen.setSize(sf::Vector2f(50.f, 5.f));
    healthBarGreen.setFillColor(sf::Color::Green);

    // Setup wave text
    waveText.setFont(uiFont);
    waveText.setCharacterSize(20);
    waveText.setFillColor(sf::Color::White);
    waveText.setStyle(sf::Text::Bold);
    waveText.setPosition(600.f, 10.f);
    waveText.setString("WAVE: 1/3");

    // Setup game over text
    gameOverText.setFont(uiFont);
    gameOverText.setCharacterSize(50);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setStyle(sf::Text::Bold);
    gameOverText.setString("GAME OVER");

    sf::FloatRect textBounds = gameOverText.getLocalBounds();
    gameOverText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    gameOverText.setPosition(400.f, 300.f);

    // Setup MENU elements
    titleText.setFont(uiFont);
    titleText.setCharacterSize(40);
    titleText.setFillColor(sf::Color::White);
    titleText.setStyle(sf::Text::Bold);
    titleText.setString("SPACE INVADERS");
    textBounds = titleText.getLocalBounds();
    titleText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    titleText.setPosition(400.f, 150.f);

    playText.setFont(uiFont);
    playText.setCharacterSize(22);
    playText.setFillColor(sf::Color::Green);
    playText.setString("> PLAY");
    textBounds = playText.getLocalBounds();
    playText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    playText.setPosition(400.f, 300.f);

    controlsText.setFont(uiFont);
    controlsText.setCharacterSize(22);
    controlsText.setFillColor(sf::Color::White);
    controlsText.setString("  CONTROLS");
    textBounds = controlsText.getLocalBounds();
    controlsText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    controlsText.setPosition(400.f, 370.f);

    quitText.setFont(uiFont);
    quitText.setCharacterSize(22);
    quitText.setFillColor(sf::Color::White);
    quitText.setString("  QUIT");
    textBounds = quitText.getLocalBounds();
    quitText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    quitText.setPosition(400.f, 440.f);

    // Setup CONTROLS screen
    controlsTitle.setFont(uiFont);
    controlsTitle.setCharacterSize(30);
    controlsTitle.setFillColor(sf::Color::White);
    controlsTitle.setStyle(sf::Text::Bold);
    controlsTitle.setString("CONTROLS");
    textBounds = controlsTitle.getLocalBounds();
    controlsTitle.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    controlsTitle.setPosition(400.f, 100.f);

    controlsInstructions.setFont(uiFont);
    controlsInstructions.setCharacterSize(12);
    controlsInstructions.setFillColor(sf::Color::White);
    controlsInstructions.setString(
        "MOVE LEFT:  A or Left Arrow\n\n"
        "MOVE RIGHT: D or Right Arrow\n\n"
        "SHOOT:      Spacebar\n\n"
        "PAUSE:      ESC\n\n"
        "Destroy all enemies to advance\n"
        "Defeat the boss on Level 5 to win"
    );
    textBounds = controlsInstructions.getLocalBounds();
    controlsInstructions.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    controlsInstructions.setPosition(400.f, 320.f);

    backText.setFont(uiFont);
    backText.setCharacterSize(14);
    backText.setFillColor(sf::Color::Yellow);
    backText.setString("Press ESC to return to menu");
    textBounds = backText.getLocalBounds();
    backText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    backText.setPosition(400.f, 530.f);

    // Setup VICTORY screen
    victoryText.setFont(uiFont);
    victoryText.setCharacterSize(40);
    victoryText.setFillColor(sf::Color::Yellow);
    victoryText.setStyle(sf::Text::Bold);
    victoryText.setString("VICTORY!");
    textBounds = victoryText.getLocalBounds();
    victoryText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    victoryText.setPosition(400.f, 250.f);

    victorySubText.setFont(uiFont);
    victorySubText.setCharacterSize(14);
    victorySubText.setFillColor(sf::Color::White);
    victorySubText.setString("You defeated the boss!\n\nPress ESC to return to menu");
    textBounds = victorySubText.getLocalBounds();
    victorySubText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    victorySubText.setPosition(400.f, 370.f);

    // Setup LEVEL TRANSITION screen
    levelTransitionText.setFont(uiFont);
    levelTransitionText.setCharacterSize(60);
    levelTransitionText.setFillColor(sf::Color::Cyan);
    levelTransitionText.setStyle(sf::Text::Bold);
    levelTransitionText.setString("LEVEL 1");
    textBounds = levelTransitionText.getLocalBounds();  
    levelTransitionText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    levelTransitionText.setPosition(400.f, 240.f);

    levelSubText.setFont(uiFont);
    levelSubText.setCharacterSize(30);
    levelSubText.setFillColor(sf::Color::White);
    levelSubText.setString("GET READY!");
    textBounds = levelSubText.getLocalBounds();
    levelSubText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    levelSubText.setPosition(400.f, 330.f);

    skipTransitionText.setFont(uiFont);
    skipTransitionText.setCharacterSize(18);
    skipTransitionText.setFillColor(sf::Color(150, 150, 150));
    skipTransitionText.setString("PRESS SPACE TO SKIP");
    textBounds = skipTransitionText.getLocalBounds();
    skipTransitionText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
    skipTransitionText.setPosition(400.f, 540.f);

    std::cout << "Game initialized successfully!" << std::endl;
}



Game::~Game() {
    delete player;
    delete currentLevel;

    for (auto enemy : enemies) {
        delete enemy;
    }

    for (auto bullet : bullets) {
        delete bullet;
    }

    for (auto star : stars) {
        delete star;
    }
}

void Game::run() {
    while (isRunning && window.isOpen()) {
        float dt = deltaClock.restart().asSeconds();

        processEvents();
        update(dt);
        render();
    }
}

void Game::resetGame() {
    // Clear everything
    for (auto enemy : enemies) delete enemy;
    for (auto bullet : bullets) delete bullet;
    enemies.clear();
    bullets.clear();

    // Recreate player
    if (player != nullptr) {
        delete player;
    }
    player = new PlayerShip(400.f, 500.f);

    // Reset level
    currentLevelNumber = 0;
    bossLaserHitPlayer = false;

    // Start from level 1
    startLevel(1);

    std::cout << "Game reset!" << std::endl;
}

void Game::processMenuInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W) {
            selectedMenuItem--;
            if (selectedMenuItem < 0) selectedMenuItem = 2;
        }
        else if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) {
            selectedMenuItem++;
            if (selectedMenuItem > 2) selectedMenuItem = 0;
        }
        else if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space) {
            if (selectedMenuItem == 0) {
                // PLAY
                previousState = GameState::MENU;  
                currentState = GameState::PLAYING;
                resetGame();
                std::cout << "Starting game..." << std::endl;
            }
            else if (selectedMenuItem == 1) {
                // CONTROLS - viewing from menu
                previousState = GameState::MENU;  
                currentState = GameState::PAUSED;
                std::cout << "Showing controls..." << std::endl;
            }
            else if (selectedMenuItem == 2) {
                // QUIT
                isRunning = false;
                std::cout << "Quitting..." << std::endl;
            }
        }

        // Update menu item
        playText.setFillColor(selectedMenuItem == 0 ? sf::Color::Green : sf::Color::White);
        playText.setString(selectedMenuItem == 0 ? "> PLAY" : "  PLAY");

        controlsText.setFillColor(selectedMenuItem == 1 ? sf::Color::Green : sf::Color::White);
        controlsText.setString(selectedMenuItem == 1 ? "> CONTROLS" : "  CONTROLS");

        quitText.setFillColor(selectedMenuItem == 2 ? sf::Color::Green : sf::Color::White);
        quitText.setString(selectedMenuItem == 2 ? "> QUIT" : "  QUIT");

        sf::FloatRect bounds;

        bounds = playText.getLocalBounds();
        playText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

        bounds = controlsText.getLocalBounds();
        controlsText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

        bounds = quitText.getLocalBounds();
        quitText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
    }
}

void Game::processPlayingInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Space) {
            if (player != nullptr && player->isAlive()) {
                Bullet* bullet = player->shoot();
                if (bullet != nullptr) {
                    bullets.push_back(bullet);
                }
            }
        }

        if (event.key.code == sf::Keyboard::Escape) {
            previousState = GameState::PLAYING;  
            currentState = GameState::PAUSED;
            std::cout << "Game paused (showing controls)" << std::endl;
        }

        if (event.key.code == sf::Keyboard::N) {
            std::cout << "Skipping to next level..." << std::endl;
            nextLevel();
        }
    }
}

void Game::processGameOverInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::R) {
            currentState = GameState::PLAYING;
            resetGame();
            std::cout << "Restarting game..." << std::endl;
        }
        else if (event.key.code == sf::Keyboard::Escape) {
            currentState = GameState::MENU;
            selectedMenuItem = 0;
            std::cout << "Returning to menu..." << std::endl;
        }
    }
}

void Game::processVictoryInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Enter) {
            currentState = GameState::MENU;
            selectedMenuItem = 0;
            std::cout << "Returning to menu..." << std::endl;
        }
    }
}

void Game::processControlsInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            
            if (previousState == GameState::PLAYING) {
                currentState = GameState::PLAYING;
                std::cout << "Resuming game..." << std::endl;
            }
            else {
                currentState = GameState::MENU;
                std::cout << "Returning to menu..." << std::endl;
            }
        }
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            isRunning = false;
        }

        switch (currentState) {
        case GameState::MENU:
            processMenuInput(event);
            break;
        case GameState::PLAYING:
            processPlayingInput(event);
            break;
        case GameState::PAUSED:
            processControlsInput(event);
            break;
        case GameState::GAME_OVER:
            processGameOverInput(event);
            break;
        case GameState::VICTORY:
            processVictoryInput(event);
            break;
        case GameState::LEVEL_TRANSITION:  
            processTransitionInput(event);
            break;
        }
    }
}

void Game::updateMenu(float dt) {
    for (size_t i = 0; i < stars.size(); i++) {
        stars[i]->update(dt);

        if (stars[i]->isOffScreen()) {
            delete stars[i];
            stars.erase(stars.begin() + i);
            i--;
        }
    }

    starSpawnTimer += dt;
    if (starSpawnTimer >= 0.1f) {
        float x = static_cast<float>(rand() % 800);
        float y = -10.f;
        float size = 1.f + static_cast<float>(rand() % 2);
        float speed = 20.f + static_cast<float>(rand() % 40);

        stars.push_back(new Star(x, y, size, speed));
        starSpawnTimer = 0.f;
    }
}

void Game::updatePlaying(float dt) {
    if (player != nullptr && !player->isAlive()) {
        currentState = GameState::GAME_OVER;
        std::cout << "GAME OVER!" << std::endl;
        return;
    }

    for (size_t i = 0; i < stars.size(); i++) {
        stars[i]->update(dt);

        if (stars[i]->isOffScreen()) {
            delete stars[i];
            stars.erase(stars.begin() + i);
            i--;
        }
    }

    starSpawnTimer += dt;
    if (starSpawnTimer >= 0.1f) {
        float x = static_cast<float>(rand() % 800);
        float y = -10.f;
        float size = 1.f + static_cast<float>(rand() % 2);
        float speed = 20.f + static_cast<float>(rand() % 40);

        stars.push_back(new Star(x, y, size, speed));
        starSpawnTimer = 0.f;
    }

    if (currentLevel != nullptr) {
        currentLevel->update(dt, enemies);

        if (currentLevel->isComplete()) {
            nextLevel();
        }
    }

    if (player->isAlive()) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
            player->moveLeft(dt);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
            player->moveRight(dt);
        }

        player->update(dt);
        player->clampToScreen(800.f);
    }

    for (size_t i = 0; i < enemies.size(); i++) {
        RamEnemy* ramEnemy = dynamic_cast<RamEnemy*>(enemies[i]);
        if (ramEnemy != nullptr && player->isAlive()) {
            ramEnemy->setTarget(player->getPosition());
        }

        BossEnemy* boss = dynamic_cast<BossEnemy*>(enemies[i]);
        if (boss != nullptr) {
            if (boss->isLaserActive() && player->isAlive()) {
                if (boss->getLaserBounds().intersects(player->getBounds())) {
                    if (!bossLaserHitPlayer) {
                        player->takeDamage(50.f);
                        bossLaserHitPlayer = true;
                        std::cout << "PLAYER HIT BY LASER! Health: " << player->getHealth() << std::endl;
                    }
                }
            }
            else {
                bossLaserHitPlayer = false;
            }

            if (boss->shouldSpawnRamEnemy()) {
                sf::Vector2f leftShoulder = boss->getLeftShoulderPosition();
                enemies.push_back(new RamEnemy(leftShoulder.x, leftShoulder.y, 0.03f));

                if (boss->getHealth() <= 33.f) {
                    sf::Vector2f rightShoulder = boss->getRightShoulderPosition();
                    enemies.push_back(new RamEnemy(rightShoulder.x, rightShoulder.y, 0.03f));
                }

                std::cout << "Boss spawned mini Ram Enemies!" << std::endl;
            }
        }

        enemies[i]->update(dt);

        if (dynamic_cast<ShooterEnemy*>(enemies[i]) != nullptr) {
            if (rand() % 200 == 0) {
                Bullet* bullet = enemies[i]->shoot();
                if (bullet != nullptr) {
                    bullets.push_back(bullet);
                }
            }
        }
        else if (boss != nullptr && !boss->isLaserActive()) {
            if (rand() % 60 == 0) {
                static bool shootLeft = true;
                sf::Vector2f shootPos = shootLeft ? boss->getLeftShoulderPosition() : boss->getRightShoulderPosition();
                shootLeft = !shootLeft;

                bullets.push_back(new Bullet(shootPos, BulletType::BOSS));
            }
        }

        if (ramEnemy != nullptr && enemies[i]->getPosition().y > 650.f) {
            std::cout << "RamEnemy crashed!" << std::endl;
            delete enemies[i];
            enemies.erase(enemies.begin() + i);
            i--;
            continue;
        }

        if (!enemies[i]->isAlive()) {
            std::cout << "Enemy destroyed!" << std::endl;
            delete enemies[i];
            enemies.erase(enemies.begin() + i);
            i--;
        }
    }

    for (size_t i = 0; i < bullets.size(); i++) {
        bullets[i]->update(dt);

        if (bullets[i]->isOffScreen(600.f)) {
            delete bullets[i];
            bullets.erase(bullets.begin() + i);
            i--;
        }
    }

    checkCollisions();
    updateUI();
}

void Game::updateGameOver(float dt) {
    for (size_t i = 0; i < stars.size(); i++) {
        stars[i]->update(dt);

        if (stars[i]->isOffScreen()) {
            delete stars[i];
            stars.erase(stars.begin() + i);
            i--;
        }
    }

    starSpawnTimer += dt;
    if (starSpawnTimer >= 0.1f) {
        float x = static_cast<float>(rand() % 800);
        float y = -10.f;
        float size = 1.f + static_cast<float>(rand() % 2);
        float speed = 20.f + static_cast<float>(rand() % 40);

        stars.push_back(new Star(x, y, size, speed));
        starSpawnTimer = 0.f;
    }
}

void Game::update(float dt) {
    switch (currentState) {
    case GameState::MENU:
        updateMenu(dt);
        break;
    case GameState::PLAYING:
        updatePlaying(dt);
        break;
    case GameState::PAUSED:
        break;
    case GameState::GAME_OVER:
        updateGameOver(dt);
        break;
    case GameState::VICTORY:
        break;
    case GameState::LEVEL_TRANSITION:
        updateTransition(dt);
        break;
    }
}

void Game::renderMenu() {
    window.clear(sf::Color::Black);

    for (auto star : stars) {
        star->render(window);
    }

    window.draw(titleText);
    window.draw(playText);
    window.draw(controlsText);
    window.draw(quitText);

    window.display();
}

void Game::renderPlaying() {
    window.clear(sf::Color::Black);

    for (auto star : stars) {
        star->render(window);
    }

    if (player != nullptr && player->isAlive()) {
        player->render(window);
    }

    for (auto bullet : bullets) {
        bullet->render(window);
    }

    BossEnemy* boss = nullptr;
    for (auto enemy : enemies) {
        BossEnemy* bossCheck = dynamic_cast<BossEnemy*>(enemy);
        if (bossCheck != nullptr) {
            boss = bossCheck;
        }
        else {
            enemy->render(window);
        }
    }

    if (boss != nullptr) {
        boss->render(window);
    }

    renderUI();

    window.display();
}

void Game::renderGameOver() {
    window.clear(sf::Color::Black);

    for (auto star : stars) {
        star->render(window);
    }

    window.draw(gameOverText);

    sf::Text restartText;
    restartText.setFont(uiFont);
    restartText.setCharacterSize(15);  
    restartText.setFillColor(sf::Color::White);
    restartText.setString("PRESS R TO RESTART  |  PRESS ESC FOR MENU");

    sf::FloatRect bounds = restartText.getLocalBounds();
    restartText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
    restartText.setPosition(400.f, 370.f);

    window.draw(restartText);

    window.display();
}

void Game::renderVictory() {
    window.clear(sf::Color::Black);

    for (auto star : stars) {
        star->render(window);
    }

    window.draw(victoryText);
    window.draw(victorySubText);

    window.display();
}

void Game::renderControls() {
    window.clear(sf::Color::Black);

    for (auto star : stars) {
        star->render(window);
    }

    window.draw(controlsTitle);
    window.draw(controlsInstructions);

    
    if (previousState == GameState::PLAYING) {
        backText.setString("PRESS ESC TO RESUME GAME");
    }
    else {
        backText.setString("PRESS ESC TO RETURN TO MENU");
    }

    
    sf::FloatRect bounds = backText.getLocalBounds();
    backText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    window.draw(backText);

    window.display();
}

void Game::render() {
    switch (currentState) {
    case GameState::MENU:
        renderMenu();
        break;
    case GameState::PLAYING:
        renderPlaying();
        break;
    case GameState::PAUSED:
        renderControls();
        break;
    case GameState::GAME_OVER:
        renderGameOver();
        break;
    case GameState::VICTORY:
        renderVictory();
        break;
    case GameState::LEVEL_TRANSITION: 
        renderTransition();
        break;
    }
}

void Game::updateUI() {
    if (player != nullptr && player->isAlive()) {
        sf::Vector2f playerPos = player->getPosition();
        float healthBarX = playerPos.x - 26.f;
        float healthBarY = playerPos.y + 35.f;

        healthBarBackground.setPosition(healthBarX, healthBarY);
        healthBarRed.setPosition(healthBarX + 1.f, healthBarY + 1.f);
        healthBarGreen.setPosition(healthBarX + 1.f, healthBarY + 1.f);

        float healthPercent = player->getHealth() / player->getMaxHealth();
        healthBarGreen.setSize(sf::Vector2f(50.f * healthPercent, 5.f));
    }

    if (currentLevel != nullptr) {
        int currentWave = currentLevel->getCurrentWave();
        int totalWaves = currentLevel->isBossLevel() ? 1 : 3;

        std::string waveStr = "WAVE: " + std::to_string(currentWave) + "/" + std::to_string(totalWaves);
        waveText.setString(waveStr);

        sf::FloatRect textBounds = waveText.getLocalBounds();
        waveText.setPosition(790.f - textBounds.width, 10.f);
    }
}

void Game::renderUI() {
    if (player != nullptr && player->isAlive()) {
        window.draw(healthBarBackground);
        window.draw(healthBarRed);
        window.draw(healthBarGreen);
    }

    if (currentState == GameState::PLAYING) {
        window.draw(waveText);
    }
}

void Game::checkCollisions() {
    for (size_t i = 0; i < bullets.size(); i++) {
        if (bullets[i]->getType() != BulletType::PLAYER) continue;

        for (size_t j = 0; j < enemies.size(); j++) {
            if (bullets[i]->getBounds().intersects(enemies[j]->getBounds())) {
                enemies[j]->takeDamage(10.f);

                std::cout << "Hit! Enemy health: " << enemies[j]->getHealth() << std::endl;

                delete bullets[i];
                bullets.erase(bullets.begin() + i);
                i--;
                break;
            }
        }
    }

    for (size_t i = 0; i < bullets.size(); i++) {
        if (bullets[i]->getType() == BulletType::PLAYER) continue;

        if (player->isAlive() && bullets[i]->getBounds().intersects(player->getBounds())) {
            player->takeDamage(10.f);

            std::cout << "Player hit! Health: " << player->getHealth() << std::endl;

            delete bullets[i];
            bullets.erase(bullets.begin() + i);
            i--;

            if (!player->isAlive()) {
                std::cout << "GAME OVER!" << std::endl;
            }
        }
    }

    for (size_t i = 0; i < enemies.size(); i++) {
        RamEnemy* ramEnemy = dynamic_cast<RamEnemy*>(enemies[i]);
        if (ramEnemy != nullptr && player->isAlive()) {
            if (ramEnemy->getBounds().intersects(player->getBounds())) {
                player->takeDamage(20.f);

                std::cout << "Ram collision! Player health: " << player->getHealth() << std::endl;

                delete enemies[i];
                enemies.erase(enemies.begin() + i);
                i--;

                if (!player->isAlive()) {
                    std::cout << "GAME OVER!" << std::endl;
                }
            }
        }
    }
}

void Game::startLevel(int levelNum) {
    std::cout << "=== PREPARING LEVEL " << levelNum << " ===" << std::endl;

    // Clear existing enemies
    for (auto enemy : enemies) {
        delete enemy;
    }
    enemies.clear();

    // Delete old level
    if (currentLevel != nullptr) {
        delete currentLevel;
    }

    // Create new level
    currentLevel = new Level(levelNum);
    currentLevelNumber = levelNum;

    // Update transition text
    if (levelNum == 5) {
        levelTransitionText.setString("LEVEL 5");
        levelSubText.setString("BOSS FIGHT!");
        levelTransitionText.setFillColor(sf::Color::Red);
        levelSubText.setFillColor(sf::Color::Yellow);
    }
    else {
        levelTransitionText.setString("LEVEL " + std::to_string(levelNum));
        levelSubText.setString("GET READY!");
        levelTransitionText.setFillColor(sf::Color::Cyan);
        levelSubText.setFillColor(sf::Color::White);
    }

    
    sf::FloatRect bounds = levelTransitionText.getLocalBounds();
    levelTransitionText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    bounds = levelSubText.getLocalBounds();
    levelSubText.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    // Trigger transition screen
    currentState = GameState::LEVEL_TRANSITION;
    transitionTimer = 0.f;
}

void Game::nextLevel() {
    currentLevelNumber++;

    if (currentLevelNumber > 5) {
        std::cout << "=== YOU WIN! ===" << std::endl;
        currentState = GameState::VICTORY;
        return;
    }

    startLevel(currentLevelNumber);
}

void Game::processTransitionInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Space || event.key.code == sf::Keyboard::Enter) {
            
            currentState = GameState::PLAYING;
            transitionTimer = 0.f;
            std::cout << "Skipping level transition..." << std::endl;
        }
    }
}

void Game::updateTransition(float dt) {
    // Update stars in background
    for (size_t i = 0; i < stars.size(); i++) {
        stars[i]->update(dt);

        if (stars[i]->isOffScreen()) {
            delete stars[i];
            stars.erase(stars.begin() + i);
            i--;
        }
    }

    starSpawnTimer += dt;
    if (starSpawnTimer >= 0.1f) {
        float x = static_cast<float>(rand() % 800);
        float y = -10.f;
        float size = 1.f + static_cast<float>(rand() % 2);
        float speed = 20.f + static_cast<float>(rand() % 40);

        stars.push_back(new Star(x, y, size, speed));
        starSpawnTimer = 0.f;
    }

   
    transitionTimer += dt;
    if (transitionTimer >= transitionDuration) {
        currentState = GameState::PLAYING;
        transitionTimer = 0.f;
        std::cout << "Starting level " << currentLevelNumber << "!" << std::endl;
    }
}

void Game::renderTransition() {
    window.clear(sf::Color::Black);

    // Draw stars
    for (auto star : stars) {
        star->render(window);
    }

    // Draw level text
    window.draw(levelTransitionText);
    window.draw(levelSubText);
    window.draw(skipTransitionText);  

    window.display();
}