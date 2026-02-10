#include "Game.h"

#include <iostream>
#include <SFML/Graphics.hpp>
#include <time.h>

const float window_X = 400;
const float window_Y = 500;
const float StartButton_X = 200;
const float StartButton_Y = 40;

plat platforms[10];

sf::RectangleShape player({p.width, p.height});
sf::Font czcionka("font/arialceb.ttf");
sf::Text punkty_text(czcionka);

float h = 200;
int points = 0;
bool czy_zdobyto = 0;
float prev_y = p.y;
int od_ktorej_sie_odbil = -1;
float start_x = p.x;
float start_y = p.y;


// ------------- Function definitions ----------------------

void update()
{
    prev_y = p.y;
    update_player_pos();
    add_point();
    move_screen();
    if (is_colission()) bounce(od_ktorej_sie_odbil);
    bounce_plat_from_screen_side();
}

void draw(sf::Sprite ufoSprite, sf::Sprite planeSprite, sf::Sprite cloudSprite, sf::Sprite platformSprite, sf::Sprite playerSprite)
{
    clear_change_sky();
    draw_platforms(ufoSprite, planeSprite, cloudSprite, platformSprite);
    punkty_text.setString("Punkty: " + std::to_string(points));
    window.draw(punkty_text);
    draw_player(playerSprite);
    window.display();
}

void generate_floor(float x, float y, sf::Texture texture)
{
    for (int i = 0; i < x; i += (x/10.f))
    {
        sf::Sprite sprite(texture);
        float scale = x / 10.f;
        sprite.setScale(sf::Vector2f(scale, scale));
        sprite.setPosition(sf::Vector2f(i*10,y-10));
    }
}

bool is_colission()
{
    // check collisions with different platform types
    for (int i = 0; i < 10; i++)
    {

        // ==================== collision with grass =====================

        if (platforms[i].plane == false and platforms[i].ufo == false and platforms[i].cloud == false)
        {
            if     (
                        // x condition
                        p.x + p.width > platforms[i].x &&
                        p.x < platforms[i].x + platforms[i].width &&
                        // y condition
                        p.y + p.height > platforms[i].y &&
                        p.y + p.height < platforms[i].y + platforms[i].height+5 &&
                        p.y_speed > 0 // collision cannot happen if player is going upwards
                    )
                {
                    od_ktorej_sie_odbil = i;
                    return true;
                }
            }

        // ======================== collision with cloud ===================

        if (platforms[i].cloud)
        {
            if (
                // x condition
                p.x + p.width > platforms[i].x - 25 &&
                p.x < platforms[i].x + 25 &&
                // y condition
                p.y + p.height > platforms[i].y &&
                p.y + p.height < platforms[i].y + platforms[i].height+5 &&
                p.y_speed > 0 // collision cannot happen if player is going upwards
            )
            {
                od_ktorej_sie_odbil = i;
                return true;
            }
        }

        // ====================== collision with plane =========

        if (platforms[i].plane)
        {
            if (
                // x condition
                p.x + p.width > platforms[i].x - 25 &&
                p.x < platforms[i].x + 25 &&
                // y condition
                p.y + p.height > platforms[i].y &&
                p.y + p.height < platforms[i].y + platforms[i].height+5 &&
                p.y_speed > 0 // collision cannot happen if player is going upwards
            )
            {
                od_ktorej_sie_odbil = i;
                return true;
            }
        }

        // ============================ collision with UFO =================

        if (platforms[i].ufo)
        {
            if (
                // x condition
                p.x + p.width > platforms[i].x - 25 &&
                p.x < platforms[i].x + 25 &&
                // y condition
                p.y + p.height > platforms[i].y &&
                p.y + p.height < platforms[i].y + platforms[i].height+5 &&
                p.y_speed > 0 // collision cannot happen if player is going upwards
            )
            {
                od_ktorej_sie_odbil = i;
                return true;
            }
        }

    }
    return false;
}

void bounce(int plat_num)
{
    p.y = platforms[plat_num].y - p.height;
    p.y_speed = -10;
    if (platforms[plat_num].cloud || platforms[plat_num].ufo)
    {
        platforms[plat_num].aktywna = false;
        platforms[plat_num].height = 0;
    }
}

void move_screen()
{
    // if player is above height h then screen is going upwards
    if (p.y < h)
    {
        // platforms
        for (int i = 0; i < 10; i++)
        {
            p.y = h;
            platforms[i].y = platforms[i].y - p.y_speed;
            if (platforms[i].y > 500)
            {
                platforms[i].y = 0;
                platforms[i].x = rand() % 400;
                platforms[i].aktywna = true;
                platforms[i].height = 5;
                // change platform type
                plat_change_type(i);
            }
        }
    }
}

void plat_change_type(int plat_num)
{
    if (points >= 20 and points < 40 and rand() % 6 == 0)
    {
        platforms[plat_num].plane = false;
        platforms[plat_num].cloud = true;
        platforms[plat_num].ufo = false;
    }
    if (points >= 40 and points < 60 and rand() % 6 == 0)
    {
        platforms[plat_num].plane = true;
        platforms[plat_num].cloud = false;
        platforms[plat_num].ufo = false;
    }
    if (points >= 60 && rand() % 8 == 0)
    {
        platforms[plat_num].plane = false;
        platforms[plat_num].cloud = false;
        platforms[plat_num].ufo = true;
    }
}

void draw_platforms(sf::Sprite ufoSprite, sf::Sprite planeSprite, sf::Sprite cloudSprite, sf::Sprite platformSprite)
{
        for (int i = 0; i < 10; i++)
        {
            if (platforms[i].aktywna == false) continue;
            if (platforms[i].ufo)
            {
                ufoSprite.setOrigin(
                    {ufoSprite.getTexture().getSize().x /2.f,
                    ufoSprite.getTexture().getSize().y / 2.f}
                    );

                float textureWidth = ufoSprite.getTexture().getSize().x;
                float scale = 50.f / textureWidth;
                if (platforms[i].x_speed > 0)
                {
                    ufoSprite.setScale({scale, scale});
                }
                else
                {
                    ufoSprite.setScale({-scale, scale});
                }
                ufoSprite.setPosition({platforms[i].x, platforms[i].y});
                window.draw(ufoSprite);
            }
            else if (platforms[i].plane)
            {
                planeSprite.setOrigin(
                    {planeSprite.getTexture().getSize().x / 2.f,
                    planeSprite.getTexture().getSize().y / 2.f}
                );
                float textureWidth = planeSprite.getTexture().getSize().x;
                float scale = 50.f / textureWidth;
                if (platforms[i].x_speed > 0)
                    planeSprite.setScale({ scale, scale});
                else
                    planeSprite.setScale({-scale, scale});

                planeSprite.setPosition({platforms[i].x, platforms[i].y});
                window.draw(planeSprite);
            }
            else if (platforms[i].cloud)
            {
                cloudSprite.setOrigin(
                    {cloudSprite.getTexture().getSize().x / 2.f,
                    cloudSprite.getTexture().getSize().y / 2.f}
                );

                float textureWidth = cloudSprite.getTexture().getSize().x;
                float scale = 50.f / textureWidth;
                cloudSprite.setScale({ scale, scale});

                cloudSprite.setPosition({platforms[i].x, platforms[i].y});
                window.draw(cloudSprite);
            }
            else
            {
                float textureWidth = platformSprite.getTexture().getSize().x;
                float scale = 30.f / textureWidth;
                platformSprite.setScale({scale, scale});
                platformSprite.setPosition({platforms[i].x, platforms[i].y});
                window.draw(platformSprite);
            }
        }
}

void clear_change_sky()
{
    // clearing the screen and changing the sky color
    if (points < 20) window.clear(sf::Color(135, 206, 235));
    if (points >= 20 and points < 40) window.clear(sf::Color(100, 170, 220));
    if (points >= 40 and points < 60) window.clear(sf::Color(60, 90, 160));
    if (points >= 60) window.clear(sf::Color(10, 10, 30));
}

void bounce_plat_from_screen_side()
{
    for (int i = 0; i < 10; i++)
    {
        if (platforms[i].x <= 0 || platforms[i].x >= 400)
        {
            platforms[i].x_speed *= -1;
        }
        if (platforms[i].plane || platforms[i].ufo)
        {
            platforms[i].x += platforms[i].x_speed;
        }
    }
}

bool game_over()
{
    if (points > 0)
    {
        if (p.y > 500)
        {
            std::cout << "Game Over, You managed to get: " << points << " points!" << std::endl;
            return true;
        }
    }
    return false;
}

void add_point()
{
    if (p.y >= h + 50)
    {
        czy_zdobyto = 0;
    }
    if (prev_y >= h && p.y < h && czy_zdobyto == 0)
    {
        points++;
        czy_zdobyto = 1;
    }
}

void resetGame()
{
    //player.setFillColor(sf::Color::Blue);
    player.setPosition({start_x, start_y});
    points = 0;
    for (int i = 0; i < 10; i++)
    {
        platforms[i].x = rand() % 400;
        platforms[i].y = rand() % 500;
    }
}