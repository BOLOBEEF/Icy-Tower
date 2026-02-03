#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <SFML/Audio.hpp>
#include <iomanip>
using namespace std;
using namespace sf;

// GLOBAL VARIABLES
Event event;
RenderWindow window = { VideoMode::getDesktopMode(), "Icy Towers" };
Vector2u windowSize = window.getSize();
View gameCamera = window.getDefaultView();
int menuIndex = 1;

Clock timeClock;
Clock dtClock;
float dt = 0;

// Game variables
float playerSpeed = 100.0f;
float playerJump = 120.0f;
float gravity = 40.8f;
bool wantsToJump = false;
float highestPlayerY;
float camY;
float highestplat;
float platformSpacing = 175.0f;

// runtime
Texture playerTexture;
Sprite player;

Texture groundTexture;
Sprite ground;

Sprite platform[10];

float velocityX = 0;
float velocityY = 0;
bool isGrounded = false;

// Score
int score = 0;
Font gameFont;
Text scoreText;
Texture amazingTexture;
Sprite phrase;
bool showPhrase = false;
Clock phraseClock;

// Random helpers
int RandomRange(int start, int end) {
    return rand() % (end + 1 - start) + start;
}

float RandomRangeF(float start, float end) {
    float random = rand() % (int)(end * 10 + 1 - start * 10) + start * 10;
    return random / 10.0f;
}

// START GAME
void Start() {
    srand(timeClock.getElapsedTime().asSeconds());

    // Load font
    if (!gameFont.loadFromFile("C:\\Users\\legend\\OneDrive\\Desktop\\sfml\\Copy of SFML Template\\SFML Template\\icy-tower-menu.otf")) {
        cout << "Font not loaded!" << endl;
    }
    scoreText.setFont(gameFont);
    scoreText.setCharacterSize(80);
    scoreText.setFillColor(Color::White);
    scoreText.setString("Score: 0");

    // Load amazing phrase
    if (!amazingTexture.loadFromFile("C:\\Users\\legend\\OneDrive\\Desktop\\sfml\\Copy of SFML Template\\SFML Template\\amazing.jpg")) {
        cout << "Phrase image not loaded!" << endl;
    }
    phrase.setTexture(amazingTexture);

    // Player
    playerTexture.loadFromFile("C:\\Users\\legend\\OneDrive\\Desktop\\sfml\\Copy of SFML Template\\SFML Template\\redshrikemod1.png");
    player.setTexture(playerTexture);
    player.setTextureRect(IntRect(0, 0, 48, 56));
    player.setOrigin(player.getLocalBounds().width / 2.0f, player.getLocalBounds().height);
    player.setPosition(windowSize.x / 2.0f, windowSize.y / 2.0f);
    highestPlayerY = player.getPosition().y;
    camY = highestPlayerY - 200;

    // Ground
    groundTexture.loadFromFile("C:\\Users\\legend\\OneDrive\\Desktop\\sfml\\Copy of SFML Template\\SFML Template\\ground.png");
    ground.setTexture(groundTexture);
    ground.setOrigin(player.getLocalBounds().width / 2.0f, player.getLocalBounds().height / 2.0f);
    ground.setPosition(windowSize.x / 2.0f, windowSize.y - 200.0f);
    ground.setScale(10, 1);

    // Platforms initial
    for (int i = 0; i < 10; i++) {
        platform[i].setTexture(groundTexture);
        platform[i].setPosition(RandomRange(-300, 300) + windowSize.x / 2, (i * platformSpacing) - 175);
        platform[i].setOrigin(platform[i].getLocalBounds().width / 2.0f, platform[i].getLocalBounds().height / 2.0f);
        platform[i].setScale(RandomRangeF(0.6, 1.4), 0.05f);
    }

    highestplat = platform[0].getPosition().y;
    for (int i = 1; i < 10; i++)
        highestplat = min(highestplat, platform[i].getPosition().y);
}

// Player jump
void Jump() {
    velocityY = -playerJump;
    isGrounded = false;
    wantsToJump = false;
}

// Collision with platforms and ground
void PlayerCollision(Sprite other) {
    bool isFalling = velocityY > 0.1f;
    bool isInOtherX = player.getPosition().x > other.getGlobalBounds().left && player.getPosition().x < other.getGlobalBounds().left + other.getGlobalBounds().width;
    float deltaY = player.getPosition().y - other.getGlobalBounds().top;
    bool isInOtherY = deltaY <= 50.0f && deltaY >= 0;

    if (isFalling && isInOtherY && isInOtherX) {
        player.setPosition(player.getPosition().x, other.getGlobalBounds().top);
        velocityY = 0;
        isGrounded = true;
    }
}

// Event loop
void GameEventLoop(Event event) {
    if (event.type == Event::KeyPressed && (event.key.code == Keyboard::Space || event.key.code == Keyboard::Up)) {
        if (isGrounded) Jump();
        else wantsToJump = true;
    }
}

// Camera follow + Score
void gamecam() {
    if (player.getPosition().y < highestPlayerY)
        highestPlayerY = player.getPosition().y;

    float targetY = highestPlayerY - 100;
    camY += (targetY - camY) * 5.0f * dt;

    gameCamera.setCenter(windowSize.x / 2.0f, camY);
    window.setView(gameCamera);

    // Update score
    score = max(score, int(windowSize.y - highestPlayerY) / 100);
    scoreText.setString("Score: " + to_string(score));
    scoreText.setPosition(gameCamera.getCenter().x - windowSize.x / 2 + 50, camY - windowSize.y / 2 + 50);

    // Show amazing phrase every 50 points
    if (score > 0 && score % 50 == 0 && !showPhrase) {
        showPhrase = true;
        phraseClock.restart();
    }

    if (showPhrase && phraseClock.getElapsedTime().asSeconds() > 1.0f) {
        showPhrase = false;
    }

    phrase.setPosition(gameCamera.getCenter().x - phrase.getGlobalBounds().width / 2,
        camY - windowSize.y / 2 + 200);
}

// Platforms respawn
void platforms() {
    for (int i = 0; i < 10; i++) {
        if (platform[i].getPosition().y > camY + windowSize.y / 2 + 120) {
            highestplat -= platformSpacing + RandomRange(-20, 20);
            platform[i].setPosition(RandomRange(-300, 300) + windowSize.x / 2, highestplat);
            platform[i].setScale(RandomRangeF(0.6, 1.4), 0.05f);
        }
    }
}

// WALL COLLISION
void WallCollision(Sprite& player, float windowWidth) {
    float halfWidth = player.getLocalBounds().width / 2.0f;

    // Right wall
    if (player.getPosition().x + halfWidth > windowWidth) {
        player.setPosition(windowWidth - halfWidth, player.getPosition().y);
        player.move(-playerSpeed, -playerJump);
    }
    // Left wall
    else if (player.getPosition().x - halfWidth < 0) {
        player.setPosition(halfWidth, player.getPosition().y);
        player.move(playerSpeed, -playerJump);
    }
}

// Update game logic
void UpdateGame() {
    if (Keyboard::isKeyPressed(Keyboard::Right))
        velocityX = playerSpeed;
    else if (Keyboard::isKeyPressed(Keyboard::Left))
        velocityX = -playerSpeed;
    else
        velocityX = 0.0f;

    velocityY += gravity * dt;

    // Ground and platforms collision
    PlayerCollision(ground);
    for (int i = 0; i < 10; i++)
        PlayerCollision(platform[i]);

    if (wantsToJump && isGrounded) Jump();

    // Move player
    player.move(velocityX * dt, velocityY * dt);

    // Wall collision
    WallCollision(player, windowSize.x);

    gamecam();
    platforms();
}

// Draw game
void DrawGame() {
    window.draw(ground);
    for (int i = 0; i < 10; i++)
        window.draw(platform[i]);
    window.draw(player);

    window.draw(scoreText);
    if (showPhrase)
        window.draw(phrase);
}

// Main Menu
void MainMenu() {
    while (window.pollEvent(event)) {
        if (event.type == Event::Closed)
            window.close();
        GameEventLoop(event);
    }

    UpdateGame();
    window.clear();
    DrawGame();
    window.display();
}

// Game loop
void Game() {
    while (window.pollEvent(event)) {
        if (event.type == Event::Closed)
            window.close();
        GameEventLoop(event);
    }

    UpdateGame();
    window.clear();
    DrawGame();
    window.display();
}

// Pause Menu
void PauseMenu() {
    while (window.pollEvent(event)) {
        if (event.type == Event::Closed)
            window.close();
        GameEventLoop(event);
    }

    UpdateGame();
    window.clear();
    DrawGame();
    window.display();
}

// Main
int main() {
    Start();

    while (window.isOpen()) {
        dt = dtClock.restart().asSeconds() * 10;

        switch (menuIndex) {
        case 0: MainMenu(); break;
        case 1: Game(); break;
        case 2: PauseMenu(); break;
        default:
            cout << "ERROR : undefined menu index" << endl;
            break;
        }
    }
    return 0;
}
