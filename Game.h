#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"



//  ------------------ Function Declarations -----------------------

void generate_floor(float x, float y, sf::Texture texture);
void update();
void draw(sf::Sprite ufoSprite, sf::Sprite planeSprite, sf::Sprite cloudSprite, sf::Sprite platformSprite, sf::Sprite playerSprite);
void bounce(int plat_num);
void bounce_plat_from_screen_side();
void move_screen();
void plat_change_type(int plat_num);
void draw_platforms(sf::Sprite ufoSprite, sf::Sprite planeSprite, sf::Sprite cloudSprite, sf::Sprite platformSprite);
void clear_change_sky();
void add_point();
void resetGame();
bool game_over();
bool is_colission();

// ------------------ Struct Declarations ------------------------

struct cloud
{
    float x;
    float y;
};

struct plat
{
    float x;
    float y;
    float width = 30;
    float height = 5;
    int czy_odbito_od_niej = 0;
    bool plane = false;
    float x_speed = 0.8;
    bool cloud = false;
    bool ufo  = false;
    bool jednorazowa = false;
    bool aktywna = true;
};

// ------------------ Global variables Declaration ------------------------

extern const float window_X;
extern const float window_Y;
extern sf::RenderWindow window;

extern plat platforms[10];
extern sf::Font czcionka;
extern sf::Text punkty_text;

extern float h;
extern int points;
extern bool czy_zdobyto;
extern float prev_y;
extern int od_ktorej_sie_odbil;
extern float start_x;
extern float start_y;