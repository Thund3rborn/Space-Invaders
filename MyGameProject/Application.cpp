#include "Application.h"

sf::Time Application::sElapsedSecs;	//as it's static it need instantiating separately

void Application::Run()
{
	Game game;
	sf::RenderWindow window(sf::VideoMode(GDC::SCREEN_RES.x, GDC::SCREEN_RES.y), "Space Invaders!");
	window.setFramerateLimit(60);

	sf::Image icon;
	if (!icon.loadFromFile("data/enemy.png"))
		assert(false);
	window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());

	sf::Clock clock;

	game.Init();

	while (window.isOpen())
	{
		bool mousepressed = false; bool mousereleased = false; bool fire = false;
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
			}
			else if (event.type == sf::Event::KeyReleased)
			{
				if (event.key.code == sf::Keyboard::Space)
				{
					fire = true;
				}
			}
			else if (event.type == sf::Event::MouseButtonPressed)
			{
				mousepressed = true;
			}
			else if (event.type == sf::Event::MouseButtonReleased)
			{
				mousereleased = true;
			}

		}

		sElapsedSecs = clock.restart();

		window.clear();


		game.Update(fire, mousereleased, mousepressed);
		game.Render(window);


		window.display();


	}

}