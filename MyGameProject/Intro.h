#pragma once
#include "SFML/Graphics.hpp"
#include <SFML/Audio.hpp>
#include "Application.h"
#include <assert.h>

class Intro
{
private:
	sf::Music gameplaymusic;
	sf::Music intromusic;
	sf::Texture logoTex;
	sf::RectangleShape theLogo;
	sf::RectangleShape playButton;
	sf::RectangleShape exitButton;
	sf::Text playButtonText;
	sf::Text exitButtonText;
	sf::Vector2f mp; //mouse pos
	bool eb_toYellow, pb_toYellow, pb_enlarge, eb_enlarge, close_game;
public:
	sf::Font font;
	bool proceedToGame;

	void Init();
	void Update(bool mousereleased, bool mousepressed);
	void Render(sf::RenderWindow&);
	void TrackMousePos(sf::RenderWindow&);
};

