#include "GameOver.h"


void GameOver::Init()
{
	gb_toYellow = false; gb_enlarge = false;

	goBackButton.setPosition(GDC::SCREEN_RES.x / 2, GDC::SCREEN_RES.y / 2);
	goBackButtonText.setPosition(goBackButton.getPosition().x, goBackButton.getPosition().y - 30.f);
}

void GameOver::Update(bool mousereleased, bool mousepressed)
{
	if (mousepressed == true)
	{
		if (goBackButton.getGlobalBounds().contains(mp))
		{
			gb_enlarge = true;
			goBackButton.setSize(sf::Vector2f(goBackButton.getSize().x * 1.1, goBackButton.getSize().y * 1.1));
			goBackButtonText.setCharacterSize(goBackButtonText.getCharacterSize() * 1.115);
		}
		else
		{
			gb_enlarge = false;
		}
	}
	else if (mousereleased == true)
	{
		if (goBackButton.getGlobalBounds().contains(mp))
		{
			//proceedToGame = true;
		}
		else
		{
			gb_enlarge = false;
		}
	}
}

void GameOver::Render(sf::RenderWindow& window)
{
	Intro intro;

	TrackMousePos(window);

	//render play button
	if (gb_toYellow == false) goBackButton.setFillColor(sf::Color(225, 225, 0, 100));
	if (gb_enlarge == false) goBackButton.setSize(sf::Vector2f(205.f, 90.f));
	goBackButton.setOrigin(goBackButton.getSize().x / 2.f, goBackButton.getSize().y / 2.f);
	window.draw(goBackButton);

	//render play button text
	goBackButtonText.setFont(intro.font);
	goBackButtonText.setString("GO BACK TO MENU");
	if (gb_enlarge == false) goBackButtonText.setCharacterSize(105);
	goBackButtonText.setOrigin(goBackButtonText.getGlobalBounds().width / 2.f, goBackButtonText.getGlobalBounds().height / 2.f);
	goBackButtonText.setFillColor(sf::Color::Black);
	window.draw(goBackButtonText);

	//if mouse cursor is hovering over the play button
	if (goBackButton.getGlobalBounds().contains(mp))
	{
		gb_toYellow = true;
		goBackButton.setFillColor(sf::Color(225, 225, 0));
	}
	else
	{
		gb_toYellow = false;
	}
}

void GameOver::TrackMousePos(sf::RenderWindow& window)
{
	mp.x = sf::Mouse::getPosition(window).x;
	mp.y = sf::Mouse::getPosition(window).y;
}
