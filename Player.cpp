#include "Game.h"
#include "Player.h"

player p;

extern sf::RectangleShape player;

void update_player_pos()
{
    // moving player left to right
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) p.x += 3, p.x_direction = 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) p.x += 3 , p.x_direction = 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) p.x -= 3 , p.x_direction = -1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) p.x -= 3 , p.x_direction = -1;

    // gravity
    p.y_speed += 0.2;
    p.y += p.y_speed;
    if (p.y > 500) p.y_speed = -10;
    player.setPosition({p.x, p.y});

    // if player falls through the side of the screen
    if (p.x < 0)
    {
        p.x = 400;
    }
    if (p.x > 400)
    {
        p.x = 0;
    }
}

void draw_player(sf::Sprite playerSprite)
{
    playerSprite.setOrigin(
                        {playerSprite.getTexture().getSize().x /2.f,
                        playerSprite.getTexture().getSize().y / 2.f}
                        );

    float textureWidth = playerSprite.getTexture().getSize().x;
    float scale = 30.f / textureWidth;
    if (p.x_direction >= 0)
    {
        playerSprite.setScale({scale, scale});
    }
    else
    {
        playerSprite.setScale({-scale, scale});
    }
    playerSprite.setPosition({p.x, p.y});
    window.draw(playerSprite);
}