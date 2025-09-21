#include <iostream>
#include "game.h"
#include "Button.h"
#include "Sound.h"

Button* last_texture = {};
constexpr float gain = 10; // громкость звуков
constexpr float pitch = 3; // скорость звуков

void open_button(std::vector<Button>& buttons, Button& pressed) {

    if (pressed.opened == true) {
        
        return;
    }
       

    if(last_texture )
    { 
        if (last_texture->texture != pressed.texture)
        {
            last_texture->opened = false;
            play_sound("button_close", gain, 2);

        } else {
            
            pressed.locked = true;
            last_texture->locked = true;
            play_sound("button_match", gain, pitch);
            last_texture = {};
            return;
        }
            
    }
    
    


    // buttons все кнопки
    // pressed сейчас нажали на это

    if (pressed.locked == false)
    {
        pressed.opened = !pressed.opened;

        play_sound("button_flip", gain, pitch);
        last_texture = &pressed;
    }
    

    /*
    - если кнопка под вопросом, её надо показать (pressed.opened = true)
    - если предыдущая кнопка была открыта и с таким же рисунок (texture), то обе кнопки открыты, иначе обе закрываются
    - открытые кнопки уже обратно не переворачиваются
    */

    unsigned count_of_pressed_buttons = 0;
    for (auto& btn : buttons)
        if (btn.locked == true)
        {
            count_of_pressed_buttons++;
            btn.opened = true;
        }
            
    
    if (count_of_pressed_buttons == buttons.size()) {
        game_run = false;
        std::cout << "YOU WIN\n";
        
    }
}

