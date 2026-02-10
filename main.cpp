#include <SFML/Graphics.hpp>

#include "Game.h"
#include "Player.h"

sf::RenderWindow window(sf::VideoMode({400, 500}), "Lista 8");

int main()
{
    srand(time(0));
    window.setFramerateLimit(60);

    sf::Texture playerTexture;
    playerTexture.loadFromFile("textures/kangur.png");
    sf::Sprite playerSprite(playerTexture);
    sf::Texture platformTexture;
    platformTexture.loadFromFile("textures/grass.png");
    sf::Sprite platformSprite(platformTexture);
    sf::Texture planeTexture;
    planeTexture.loadFromFile("textures/planeSP.png");
    sf::Sprite planeSprite(planeTexture);
    sf::Texture ufoTexture;
    ufoTexture.loadFromFile("textures/ufo1.png");
    sf::Sprite ufoSprite(ufoTexture);
    sf::Texture cloudTexture;
    cloudTexture.loadFromFile("textures/cloud1.png");
    sf::Sprite cloudSprite(cloudTexture);

    resetGame();

    // game loop

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
            if (game_over())
            {
                return 0;
            }
            update();
            draw(ufoSprite, planeSprite, cloudSprite, platformSprite, playerSprite);
    }
}













