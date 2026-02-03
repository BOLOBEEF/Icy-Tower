#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <SFML/Audio.hpp>
#include <sstream>
#include <iomanip>
using namespace std;
using namespace sf;


    
    // GLOBAL VARIABLES
    
    Event event;
    RenderWindow window = { VideoMode::getDesktopMode(), "Icy towers", Style::Fullscreen};
    Vector2u windowSize = window.getSize();
    View gameCamera = window.getDefaultView();
    int menuIndex = 1;

    Clock timeClock;
    Clock dtClock;
    float dt = 0;



    // Game variables

    // settings
    float playerSpeed = 60.0f;
    float playerJump = 100.0f;
    float gravity = 40.8f;
    bool wantsToJump = false; 

    // runtime
    Texture playerTexture;
    Sprite player;

    Texture groundTexture;
    Sprite ground;

    Sprite platform;

    float velocityX = 0;
    float velocityY = 0;
    bool isGrounded = false;


void Start() {



    
    // GAME :
    
    // Player texture

    playerTexture.loadFromFile("redshrikemod1.png");
    player.setTexture(playerTexture);
    player.setTextureRect(IntRect(0, 0, 48, 56));
    player.setOrigin(player.getLocalBounds().width / 2.0f, player.getLocalBounds().height);
    player.setPosition(windowSize.x / 2.0f, windowSize.y / 2.0f);

    groundTexture.loadFromFile("ground.png");
    ground.setTexture(groundTexture);
    ground.setOrigin(player.getLocalBounds().width / 2.0f, player.getLocalBounds().height / 2.0f);
    ground.setPosition(windowSize.x / 2.0f, windowSize.y - 200.0f);

    platform.setTexture(groundTexture);
    platform.setOrigin(platform.getLocalBounds().width / 2.0f, platform.getLocalBounds().height / 2.0f);
    platform.setPosition(windowSize.x / 2.0f + 200.0f, windowSize.y - 300.0f);
    platform.setScale(1, 0.3f);
}

void Jump() {
    velocityY = -playerJump;
    isGrounded = false;
    wantsToJump = false;
}

void PlayerCollision(Sprite other) {
    bool isFalling = velocityY > 0.1f;
    bool isInOtherX = player.getPosition().x > other.getGlobalBounds().left && player.getPosition().x < other.getGlobalBounds().left + other.getGlobalBounds().width;
    float deltaY = player.getPosition().y - other.getGlobalBounds().top;
    bool isInOtherY = deltaY <= 50.0f && deltaY >= 0;

    if  (isFalling && isInOtherY && isInOtherX)
    {
        player.setPosition(player.getPosition().x, other.getGlobalBounds().top);
        velocityY = 0;
        isGrounded = true;
    }
}

void GameEventLoop(Event event) {
    if (event.type == Event::KeyPressed && event.key.code == (Keyboard::Space || event.key.code == Keyboard::Up))
    {
        if (isGrounded) {
            Jump();
        }
        else
            wantsToJump = true;
    }
}

void UpdateGame() {
    if (Keyboard::isKeyPressed(Keyboard::Right))
        velocityX = playerSpeed;
    else if (Keyboard::isKeyPressed(Keyboard::Left))
        velocityX = -playerSpeed;
    else
        velocityX = 0.0f;

    velocityY += gravity * dt;



    // Ground collision
    PlayerCollision(ground);
    PlayerCollision(platform);

    if (wantsToJump && isGrounded) Jump();

    player.move(velocityX * dt, velocityY * dt);
}


void DrawGame() {
    window.draw(ground);
    window.draw(platform);
    window.draw(player);
}

void MainMenu() {
    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
            window.close();

        GameEventLoop(event);
    }


    UpdateGame();

    window.clear();
    DrawGame();
    window.display();
}

void Game() {
    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
            window.close();

        GameEventLoop(event);
    }


    UpdateGame();

    window.clear();
    DrawGame();
    window.display();
}

void PauseMenu() {
    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
            window.close();

        GameEventLoop(event);
    }


    UpdateGame();

    window.clear();
    DrawGame();
    window.display();
}

int main()
{
    Start();

    while (window.isOpen())
    {
        dt = dtClock.restart().asSeconds() * 10;


        switch (menuIndex)
        {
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