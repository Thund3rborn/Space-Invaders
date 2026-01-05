#include "Intro.h"
#include "Application.h"

Application app;

void Intro::Init()
{
	//load the texture for the background
	if (!logoTex.loadFromFile("data/logo.png"))
		assert(false);
	logoTex.setSmooth(true);

	//load the font
	if (!font.loadFromFile("data/font.ttf"))
		assert(false);

	//load sound effects
	if (!intromusic.openFromFile("data/intro.wav"))
		assert(false);

	//load sound effects
	if (!gameplaymusic.openFromFile("data/gameplay.wav"))
		assert(false);

	proceedToGame = false;

	theLogo.setPosition(GDC::SCREEN_RES.x / 2.f, GDC::SCREEN_RES.y / 2.f - 200.f);
	playButton.setPosition(GDC::SCREEN_RES.x / 2.f, GDC::SCREEN_RES.y / 2.f);
	playButtonText.setPosition(playButton.getPosition().x, playButton.getPosition().y - 30.f);
	exitButton.setPosition(playButton.getPosition().x, playButton.getPosition().y + 100.f);
	exitButtonText.setPosition(playButtonText.getPosition().x, playButtonText.getPosition().y + 100.f);

	pb_enlarge = false;
	pb_toYellow = false;
	eb_enlarge = false;
	eb_toYellow = false;
	close_game = false;

	intromusic.play();
}

void Intro::Update(bool mousereleased, bool mousepressed)
{
	if (mousepressed == true)
	{
		if (playButton.getGlobalBounds().contains(mp))
		{
			pb_enlarge = true;
			playButton.setSize(sf::Vector2f(playButton.getSize().x * 1.1 , playButton.getSize().y * 1.1));
			playButtonText.setCharacterSize(playButtonText.getCharacterSize() * 1.115);
		}
		else if (exitButton.getGlobalBounds().contains(mp))
		{
			eb_enlarge = true;
			exitButton.setSize(sf::Vector2f(exitButton.getSize().x * 1.1, exitButton.getSize().y * 1.1));
			exitButtonText.setCharacterSize(exitButtonText.getCharacterSize() * 1.115);
		}
		else
		{
			pb_enlarge = false;
			eb_enlarge = false;
		}
	}
	else if (mousereleased == true)
	{
		if (playButton.getGlobalBounds().contains(mp))
		{
			proceedToGame = true;
			intromusic.stop(); gameplaymusic.play();
		}
		else if (exitButton.getGlobalBounds().contains(mp))
		{
			close_game = true;
			intromusic.stop();
		}
		else
		{
			pb_enlarge = false;
			eb_enlarge = false;
		}
	}
	
}

void Intro::Render(sf::RenderWindow& window)
{
	TrackMousePos(window);

	//Render the image
	theLogo.setTexture(&logoTex);
	theLogo.setOrigin(theLogo.getSize().x / 2.f, theLogo.getSize().y / 2.f);
	theLogo.setSize(sf::Vector2f(900, 300));
	window.draw(theLogo);

	//render play button
	if (pb_toYellow == false ) playButton.setFillColor(sf::Color(225, 225, 0, 100));
	if (pb_enlarge == false) playButton.setSize(sf::Vector2f(205.f, 90.f));
	playButton.setOrigin(playButton.getSize().x / 2.f, playButton.getSize().y / 2.f);
	window.draw(playButton);

	//render play button text
	playButtonText.setFont(font);
	playButtonText.setString("PLAY");
	if (pb_enlarge == false) playButtonText.setCharacterSize(105);
	playButtonText.setOrigin(playButtonText.getGlobalBounds().width / 2.f, playButtonText.getGlobalBounds().height / 2.f);
	playButtonText.setFillColor(sf::Color::Black);
	window.draw(playButtonText);

	//render exit button
	if (eb_toYellow == false) exitButton.setFillColor(sf::Color(225, 225, 0, 100));
	if (eb_enlarge == false) exitButton.setSize(sf::Vector2f(205.f, 90.f));
	exitButton.setOrigin(exitButton.getSize().x / 2.f, exitButton.getSize().y / 2.f);
	window.draw(exitButton);

	//render exit button text
	exitButtonText.setFont(font);
	exitButtonText.setString("EXIT");
	if (eb_enlarge == false) exitButtonText.setCharacterSize(105);
	exitButtonText.setOrigin(exitButtonText.getGlobalBounds().width / 2.f, exitButtonText.getGlobalBounds().height / 2.f);
	exitButtonText.setFillColor(sf::Color::Black);
	window.draw(exitButtonText);

	//if mouse cursor is hovering over the play button
	if(playButton.getGlobalBounds().contains(mp))
	{
		pb_toYellow = true;
		playButton.setFillColor(sf::Color(225, 225, 0));
	}
	else if (exitButton.getGlobalBounds().contains(mp))
	{
		eb_toYellow = true;
		exitButton.setFillColor(sf::Color(225, 225, 0));
	}
	else
	{
		pb_toYellow = false;
		eb_toYellow = false;
	}
		
	if (close_game == true)
	{
		window.close();
	}
}

void Intro::TrackMousePos(sf::RenderWindow& window)
{
	mp.x = sf::Mouse::getPosition(window).x;
	mp.y = sf::Mouse::getPosition(window).y;
}