#pragma once
#include <string>
#include <SFML/Graphics.hpp>



struct Button {
    int x {};
    int y {};
    int size = 130;
    std::string texture {};
    bool opened {};
    bool locked{};
};

void draw_button(sf::RenderWindow& window, const Button& btn);
