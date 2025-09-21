#pragma once
#include <string>
#include <SFML/Graphics.hpp>
// https://ru.freepik.com/free-photos-vectors/png-планета

struct Texture {
    std::shared_ptr<sf::Texture> tex {};
    std::shared_ptr<sf::Sprite> spr {};
};

void load_texture(std::string name, std::string path);
void draw_texture(sf::RenderWindow& window, int x, int y, std::string name, float scale=1);