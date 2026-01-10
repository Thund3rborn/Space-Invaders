#include "Game.h"
#include <random>
#include <sstream>

GameOver gameover;
Intro intro;
OnScreenMessages osmessages;
Player player;
Bullet bullet;
Enemy enemy;

void Game::Init()
{
	intro.Init();
	player.Init();
	bullet.Init();
	enemy.Init();
	osmessages.Init();
	gameover.Init();
}

void Game::Update(bool fire, bool mousereleased, bool mousepressed)
{
	if (intro.proceedToGame == true && osmessages.stopgame == false)
	{
		InputProcessing(fire);

		player.Update();
		bullet.Update();
		enemy.Update();
		osmessages.Update();
	}
	else if (osmessages.stopgame == true)
	{
		gameover.Update(mousereleased, mousepressed);
	}
	else
	{
		intro.Update(mousereleased, mousepressed);
	}
}

void Game::Render(sf::RenderWindow& window)
{
	if (intro.proceedToGame == true && osmessages.stopgame == false)
	{
		player.Render(window);
		bullet.Render(window);
		enemy.Render(window);
		osmessages.Render(window);
	}
	else if (osmessages.stopgame == true)
	{
		gameover.Render(window);
	}
	else
	{
		intro.Render(window);
	}
}

void Game::InputProcessing(bool fire)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
	{
		player.player_velocity.x = -GDC::PLAYER_SPEED * Application::GetElapsedSecs();
		player.theplayer.move(player.player_velocity.x,0);
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
	{
		player.player_velocity.x = GDC::PLAYER_SPEED * Application::GetElapsedSecs();
		player.theplayer.move(player.player_velocity.x, 0);
	}

	//if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
	{
		if (fire == true)
		{
			bullet.Fire();
		}
	}

}

void Player::Init()
{
	theplayer.setPosition(GDC::SCREEN_RES.x / 2,GDC::PLAYER_Y_POSITION);

	//load the texture for the player
	if (!playerTex.loadFromFile("data/player.png"))
		assert(false);
	playerTex.setSmooth(true);

	//load sound effects
	if (!playerexplosion.loadFromFile("data/playerexplosion.wav"))
		assert(false);

	theplayer.setTexture(&playerTex);
	theplayer.setSize(sf::Vector2f(GDC::UNIT, GDC::UNIT));
	theplayer.setOrigin(theplayer.getSize().x / 2.f, theplayer.getSize().y / 2.f);

}

void Player::Update()
{
	KeepInScreenBoundary();
}

void Player::Render(sf::RenderWindow& window)
{
	if (playerisalive == true)
	{
		window.draw(theplayer);
	}
}

void Player::KeepInScreenBoundary()
{
	if (theplayer.getPosition().x < GDC::UNIT/2)
	{
		theplayer.setPosition(GDC::UNIT / 2, GDC::PLAYER_Y_POSITION);
	}

	if (theplayer.getPosition().x > GDC::SCREEN_RES.x - GDC::UNIT / 2)
	{
		theplayer.setPosition(GDC::SCREEN_RES.x - GDC::UNIT / 2, GDC::PLAYER_Y_POSITION);
	}
}

float Player::GetPlayerPosX()
{
	return theplayer.getPosition().x;
}

void Bullet::Init()
{
	//load the texture for the blue bullet
	if (!bulletblueTex.loadFromFile("data/bulletblue.png"))
		assert(false);
	bulletblueTex.setSmooth(true);

	//load the texture for the red bullet
	if (!bulletredTex.loadFromFile("data/bulletred.png"))
		assert(false);
	bulletredTex.setSmooth(true);

	//load sound effects
	if (!shoot.loadFromFile("data/shoot.wav"))
		assert(false);


	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS; i++)
	{
		activebullets[i] = false;

		thebulletblue[i].setTexture(&bulletblueTex);
		thebulletblue[i].setSize(sf::Vector2f(GDC::UNIT / 3, GDC::UNIT / 2));
		thebulletblue[i].setOrigin(thebulletblue[i].getSize().x / 2.f, thebulletblue[i].getSize().y / 2.f);
	}

	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS_ENEMY; i++)
	{
		active_enemybullets[i] = false;

		thebulletred[i].setTexture(&bulletredTex);
		thebulletred[i].setSize(sf::Vector2f(GDC::UNIT / 3, GDC::UNIT / 2));
		thebulletred[i].setOrigin(thebulletred[i].getSize().x / 2.f, thebulletred[i].getSize().y / 2.f);
	}
}

void Bullet::Update()
{
	thebulletblue_velocity.y = -GDC::BULLET_SPEED * Application::GetElapsedSecs();
	thebulletred_velocity.y = GDC::ENEMY_BULLET_SPEED * Application::GetElapsedSecs();

	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS; i++)
	{
		if (activebullets[i] == true)
		{
			thebulletblue[i].move(0, thebulletblue_velocity.y);
		}
		else
		{
			//making sure they will not collide with enemies while inactive
			thebulletblue[i].setPosition(0, 0);
		}
	}

	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS_ENEMY; i++)
	{
		if (active_enemybullets[i] == true)
		{
			thebulletred[i].move(0, thebulletred_velocity.y);
		}
		else
		{
			//making sure they will not collide with player while inactive
			thebulletred[i].setPosition(0, 0);
		}
	}

	Hit();
	KeepInScreenBoundary();
}

void Bullet::Render(sf::RenderWindow& window)
{
	//render player's active blue bullets on the screen
	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS; i++)
	{
		if (activebullets[i] == true)
		{
			window.draw(thebulletblue[i]);
		}
	}

	//render enemies' active red bullets on the screen
	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS_ENEMY; i++)
	{
		if (active_enemybullets[i] == true)
		{
			window.draw(thebulletred[i]);
		}
	}
}

void Bullet::Fire()
{
	if (activebullets[0] == false && activebullets[1] == false && activebullets[2] == false)
	{
		player.sound.setBuffer(bullet.shoot); player.sound.play();
		activebullets[0] = true;
		thebulletblue[0].setPosition(player.GetPlayerPosX(), GDC::PLAYER_Y_POSITION);

	}
	else if (activebullets[1] == false && activebullets[2] == false && activebullets[0] == true)
	{
		player.sound.setBuffer(bullet.shoot); player.sound.play();
		activebullets[1] = true;
		thebulletblue[1].setPosition(player.GetPlayerPosX(), GDC::PLAYER_Y_POSITION);
	}
	else if (activebullets[2] == false && activebullets[0] == true && activebullets[1] == true)
	{
		player.sound.setBuffer(bullet.shoot); player.sound.play();
		activebullets[2] = true;
		thebulletblue[2].setPosition(player.GetPlayerPosX(), GDC::PLAYER_Y_POSITION);
	}
	
}

void Bullet::EnemyFire()
{
	std::random_device rd; // obtain a random number from hardware
	std::mt19937 gen(rd()); // seed the generator
	std::uniform_int_distribution<> distr(0, 350); // define the range

	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS_ENEMY; i++)
	{
		if (distr(gen) == (double)active_enemybullets[i] && active_enemybullets[i] == false && enemy.isAlive[i] == true)
		{
			thebulletred[i].setPosition(enemy.theenemy[i].getPosition());
			active_enemybullets[i] = true;
			bullet.sound.setBuffer(bullet.shoot); bullet.sound.play();
		}
	}
}

void Bullet::Hit()
{
	//collision checking
	sf::FloatRect enemySpace[GDC::MAX_ENEMY_NUM];
	sf::FloatRect enemyBounds[GDC::MAX_ENEMY_NUM];
	sf::FloatRect enemyBulletBounds[GDC::MAX_ACTIVE_BULLETS_ENEMY];
	sf::FloatRect playerBounds = player.theplayer.getGlobalBounds();
	sf::FloatRect playerBulletBounds[GDC::MAX_ACTIVE_BULLETS];
	for (int i = 0; i < GDC::MAX_ENEMY_NUM; i++)
	{
		//enemySpace[i] = (enemy.theenemy[i].getPosition(), shape);
		enemyBounds[i] = enemy.theenemy[i].getGlobalBounds();
		enemyBulletBounds[i] = thebulletred[i].getGlobalBounds();
	}
	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS; i++)
	{
		playerBulletBounds[i] = thebulletblue[i].getGlobalBounds();
	}

	//player's bullets that hit the enemy
	for (int i = 0; i < GDC::MAX_ENEMY_NUM; i++)
	{
		if (playerBulletBounds[0].intersects(enemyBounds[i]) && enemy.isAlive[i] == true)
		{
			enemy.sound.setBuffer(enemy.enemyexplosion); enemy.sound.play();
			enemy.isAlive[i] = false;
			activebullets[0] = false;	//disable player's bullet
			osmessages.current_score += 10;
			enemy.dead_enemies++;
		}
		else if (playerBulletBounds[1].intersects(enemyBounds[i]) && enemy.isAlive[i] == true)
		{
			enemy.sound.setBuffer(enemy.enemyexplosion); enemy.sound.play();
			enemy.isAlive[i] = false;
			activebullets[1] = false;	//disable player's bullet
			osmessages.current_score += 10;
			enemy.dead_enemies++;
		}
		else if (playerBulletBounds[2].intersects(enemyBounds[i]) && enemy.isAlive[i] == true)
		{
			enemy.sound.setBuffer(enemy.enemyexplosion); enemy.sound.play();
			enemy.isAlive[i] = false;
			activebullets[2] = false;	//disable player's bullet
			osmessages.current_score += 10;
			enemy.dead_enemies++;
		}
	}

	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS_ENEMY; i++)
	{
		//enemy's bullets that hit the player
		if (enemyBulletBounds[i].intersects(playerBounds) && active_enemybullets[i] == true && player.playerisalive == true)
		{
			player.sound.setBuffer(enemy.enemyexplosion); player.sound.play();
			active_enemybullets[i] = false;
			counter++;
			osmessages.current_life_count--;

		}
		//enemy's bullet that kill the player
		if (counter == 3 && player.playerisalive == true)
		{
			player.sound.setBuffer(player.playerexplosion); player.sound.play();
			player.playerisalive = false;
		}
	}
}

void Bullet::KeepInScreenBoundary()
{
	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS; i++)
	{
		if (thebulletblue[i].getPosition().y < 0 || thebulletblue[i].getPosition().x < 0 ||
			thebulletblue[i].getPosition().y > GDC::SCREEN_RES.y || thebulletblue[i].getPosition().x > GDC::SCREEN_RES.x)
		{
			activebullets[i] = false;
		}
	}

	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS_ENEMY; i++)
	{
		if (thebulletred[i].getPosition().y < 0 || thebulletred[i].getPosition().x < 0 ||
			thebulletred[i].getPosition().y > GDC::SCREEN_RES.y || thebulletred[i].getPosition().x > GDC::SCREEN_RES.x)
		{
			active_enemybullets[i] = false;
		}
	}
}

void Enemy::Init()
{
	//load the texture for the enemies
	if (!enemyTex.loadFromFile("data/enemy.png"))
		assert(false);
	enemyTex.setSmooth(true);

	//load sound effects
	if (!enemyexplosion.loadFromFile("data/invaderkilled.wav"))
		assert(false);

	for (int i = 0; i < GDC::MAX_ENEMY_NUM; i++)
	{
		isAlive[i] = true;

		theenemy[i].setTexture(&enemyTex);
		theenemy[i].setSize(sf::Vector2f(GDC::UNIT, GDC::UNIT));
		theenemy[i].setOrigin(theenemy[i].getSize().x / 2.f, theenemy[i].getSize().y / 2.f);
		theenemy[i].setRotation(180);
	}

	int a = 0; int b = 10; int c = 20; int d = 150; int var = 0.5;
	for (int i = 0; i < GDC::MAX_ENEMY_NUM / 3; i++)
	{
		theenemy[a].setPosition((GDC::SCREEN_RES.x / 2 * var + d), GDC::SCREEN_RES.y / 2 - 300 + jump);
		theenemy[b].setPosition((GDC::SCREEN_RES.x / 2 * var + d), GDC::SCREEN_RES.y / 2 - 230 + jump);
		theenemy[c].setPosition((GDC::SCREEN_RES.x / 2 * var + d), GDC::SCREEN_RES.y / 2 - 160 + jump);
		a++; b++; c++; d += 100; var = -var;
	}
}

void Enemy::Update()
{
	enemy_velocity.x = GDC::ENEMY_SPEED * var * Application::GetElapsedSecs();
	jump = 10;
	int a = 0; int b = 10; int c = 20;
	/*for (int i = 0; i < GDC::MAX_ENEMY_NUM/3; i++)
	{
		theenemy[a].setPosition(theenemy[a].getPosition().x, theenemy[a].getPosition().y + jump);
		theenemy[b].setPosition(theenemy[b].getPosition().x, theenemy[b].getPosition().y + jump);
		theenemy[c].setPosition(theenemy[c].getPosition().x, theenemy[c].getPosition().y + jump);
		a++; b++; c++;

	}*/
	for (int i = 0; i < GDC::MAX_ENEMY_NUM; i++)
	{
		if (isAlive[i] == true)
		{
			theenemy[i].move(enemy_velocity.x, 0);
		}
	}

	if (dead_enemies >= 30)
	{
		osmessages.stopgame = true;
	}

	Attack();
	KeepInScreenBoundary();
}

void Enemy::Render(sf::RenderWindow& window)
{
	for (int i = 0; i < GDC::MAX_ENEMY_NUM; i++)
	{
		if (isAlive[i] == true)
		{
			window.draw(theenemy[i]);
		}
	}
}

void Enemy::Attack()
{
	bullet.EnemyFire();
}

void Enemy::KeepInScreenBoundary()
{
	for (int i = 0; i < GDC::MAX_ENEMY_NUM; i++)
	{
		if (isAlive[i] == true)
		{
			
			if (theenemy[i].getPosition().x >= GDC::SCREEN_RES.x - GDC::UNIT && hitright == false)
			{
				hitright = true;
				hitleft = false;
			}
			if (theenemy[i].getPosition().x <= GDC::UNIT && hitleft == false)
			{
				hitright = false;
				hitleft = true;
			}
		}
	}

	if (hitright == true && hitleft == false)
	{
		var = -var;
	}
	if (hitright == false && hitleft == true)
	{
		var = -var;
	}
	hitright = false;
	hitleft = false;
}

void OnScreenMessages::Init()
{
	current_life_count = 3;
	current_score = 0;

	lifes_left.setFont(intro.font);
	lifes_left.setCharacterSize(55);
	lifes_left.setFillColor(sf::Color::White);

	score.setFont(intro.font);
	score.setCharacterSize(60);
	score.setFillColor(sf::Color::White);
}

void OnScreenMessages::Update()
{ 
	//Update life counter
	std::stringstream l_count;
	l_count << "Lifes: " << current_life_count;
	currentlifes = l_count.str();

	//Update score counter
	std::stringstream s_count;
	s_count << "Score: " << current_score;
	currentscore = s_count.str();

	lifes_left.setPosition(GDC::SCREEN_RES.x/2 + 350, GDC::SCREEN_RES.y - 55);
	score.setPosition(GDC::SCREEN_RES.x/2 - 90, 0);
}

void OnScreenMessages::Render(sf::RenderWindow& window)
{
	//render current life counter
	lifes_left.setString(currentlifes);
	window.draw(lifes_left);

	//render score
	score.setString(currentscore);
	window.draw(score);



}