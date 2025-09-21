#include "Button.h"
#include "graphic.h"

void draw_button(sf::RenderWindow& window, const Button& btn) {
    auto texture = btn.opened ? btn.texture : "btns";
    draw_texture(window, btn.x, btn.y, texture);
}
