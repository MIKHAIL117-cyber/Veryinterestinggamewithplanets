#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <string>
#include <clocale>
#include <algorithm> 
#include <random>  
#include "graphic.h"
#include "game.h"
#include "Button.h"
#include "Sound.h"

using namespace std;

void load_textures() {
	load_texture("btn1", "Buttons\\Picture1.jpg"); // загрузка текстур кнопочек
	load_texture("btn2", "Buttons\\Picture2.jpg"); 
	load_texture("btn3", "Buttons\\Picture3.jpg"); 
	load_texture("btn4", "Buttons\\Picture4.jpg"); 
	load_texture("btn5", "Buttons\\Picture5.jpg"); 
	load_texture("btn6", "Buttons\\Picture6.jpg"); 
	load_texture("btn7", "Buttons\\Picture7.jpg"); 
	load_texture("btn8", "Buttons\\Picture8.jpg"); 
	load_texture("btn9", "Buttons\\Picture9.jpg"); 
	load_texture("btn10", "Buttons\\Picture10.jpg"); 
	load_texture("btn11", "Buttons\\Picture11.jpg"); 
	load_texture("btn12", "Buttons\\Picture12.jpg"); 
	load_texture("btn13", "Buttons\\Picture13.jpg"); 
	load_texture("btn14", "Buttons\\Picture14.jpg"); 
	load_texture("btn15", "Buttons\\Picture15.jpg"); 
	load_texture("btn16", "Buttons\\Picture16.jpg"); 
	load_texture("btn17", "Buttons\\Picture17.jpg"); 
	load_texture("btn18", "Buttons\\Picture18.jpg");
	load_texture("btns", "Buttons\\Picturequestionsign.png");

	//--
	load_texture("btn1_2", "Buttons\\Picture1.jpg");                
	load_texture("btn2_2", "Buttons\\Picture2.jpg");
	load_texture("btn3_2", "Buttons\\Picture3.jpg");
	load_texture("btn4_2", "Buttons\\Picture4.jpg");
	load_texture("btn5_2", "Buttons\\Picture5.jpg");
	load_texture("btn6_2", "Buttons\\Picture6.jpg");
	load_texture("btn7_2", "Buttons\\Picture7.jpg");
	load_texture("btn8_2", "Buttons\\Picture8.jpg");
	load_texture("btn9_2", "Buttons\\Picture9.jpg");
	load_texture("btn10_2", "Buttons\\Picture10.jpg");
	load_texture("btn11_2", "Buttons\\Picture11.jpg");
	load_texture("btn12_2", "Buttons\\Picture12.jpg");
	load_texture("btn13_2", "Buttons\\Picture13.jpg");
	load_texture("btn14_2", "Buttons\\Picture14.jpg");
	load_texture("btn15_2", "Buttons\\Picture15.jpg");
	load_texture("btn16_2", "Buttons\\Picture16.jpg");
	load_texture("btn17_2", "Buttons\\Picture17.jpg");
	load_texture("btn18_2", "Buttons\\Picture18.jpg");
}

void load_sounds() {
	load_sound("button_flip", "music\\music2.mp3");
	load_sound("button_match", "music\\music1.mp3");
	load_sound("button_close", "music\\music3.mp3");
}

int main() {
	setlocale(LC_ALL, "Ru");

	// создание окна
	sf::RenderWindow window(sf::VideoMode({ 780, 780 }), "Window!");
	if (!window.setActive()) {
		std::cerr << "Failed to set the window as active" << std::endl;
		return EXIT_FAILURE;
	}

	load_textures();
	load_sounds();

	// список уникальных текстур
	vector<string> Neptune = {
		"btn1", "btn2", "btn3", "btn4", "btn5", "btn6",
		"btn7", "btn8", "btn9", "btn10", "btn11", "btn12",
		"btn13", "btn14", "btn15", "btn16", "btn17", "btn18"
	};

	// делаем по 2 экземпляра каждой
	vector<string> textures;
	for (auto& t : Neptune) {
		textures.push_back(t);
		textures.push_back(t);
	}

	// перемешиваем в случайном порядке
	std::random_device rd;
	std::mt19937 g(rd());
	std::shuffle(textures.begin(), textures.end(), g);

	// создаём кнопки (6x6 = 36 штук)
	std::vector<Button> buttons;
	for (int y = 0; y < 6; ++y) {
		for (int x = 0; x < 6; ++x) {
			Button test;
			test.x = x * test.size;
			test.y = y * test.size;
			test.texture = textures[y * 6 + x]; // назначаем текстуру из перемешанного списка
			buttons.push_back(test);
		}
	}

	

	while (game_run) {
		// обработка событий
		while (auto event = window.pollEvent()) {
			// условия для выхода
			if (
				event->is<sf::Event::Closed>() ||
				(event->is<sf::Event::KeyPressed>() && event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Escape)
				) {
				window.close(); game_run = false;
			}

			if (event->is<sf::Event::MouseButtonReleased>() && event->getIf<sf::Event::MouseButtonReleased>()->button == sf::Mouse::Button::Left)
			{
				auto pos = sf::Mouse::getPosition(window);
				auto x = pos.x;
				auto y = pos.y;
				//cout << "Координаты мышки по x: " << x << "Координаты мышки по y: " << y << "\n";

				for (auto& btn : buttons)
					if (x >= btn.x && x <= btn.x + btn.size &&
						y >= btn.y && y <= btn.y + btn.size) {
						//std::cout << btn.texture << " pressed\n";
						open_button(buttons, btn);
					}
			}

		}

		window.clear();
		for (const auto& btn : buttons)
			draw_button(window, btn);
		window.display();
	}

	return EXIT_SUCCESS;
}
