#pragma once

#include <SFML/Graphics.hpp>

struct player
{
    float x = 100;
    float y = 100;
    float y_speed = 0;
    float width = 10;
    float height = 10;
    int x_direction = 0;
};

extern player p;

void update_player_pos();
void draw_player(sf::Sprite playerSprite);

