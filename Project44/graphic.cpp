#pragma once
#include "graphic.h"
#include <map>
#include <memory>

static std::map<std::string, Texture> textures;

void load_texture(std::string name, std::string path) {
    auto& tex = textures[name];
    tex.tex = std::make_shared<sf::Texture>(path);
    tex.spr = std::make_shared<sf::Sprite>(*tex.tex);
}

void draw_texture(sf::RenderWindow& window, int x, int y, std::string name, float scale) {
    const auto& tex = textures.at(name);
    tex.spr->setPosition(sf::Vector2f(x, y));
    tex.spr->setScale(sf::Vector2f(scale, scale));
    window.draw(*tex.spr);
}
