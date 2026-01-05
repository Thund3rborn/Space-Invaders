#pragma once
#include "SFML/Graphics.hpp"
#include <SFML/Audio.hpp>
#include "Application.h"
#include <assert.h>

class GameOver
{
private:
	bool gb_toYellow, gb_enlarge;
	sf::RectangleShape goBackButton;
	sf::Text goBackButtonText;
	sf::Vector2f mp; //mouse pos
public:
	bool gobacktomenu;
	void Init();
	void Update(bool mousereleased, bool mousepressed);
	void Render(sf::RenderWindow&);
	void TrackMousePos(sf::RenderWindow&);
};

