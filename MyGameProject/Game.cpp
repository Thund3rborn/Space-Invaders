#include "Game.h"
#include <random>
#include <sstream>

void Game::Init()
{
	this->intro.Init();
	this->player.Init();
	this->bullet.Init();
	this->enemy.Init();
	this->osmessages.Init(this->intro.font);
	this->gameover.Init();
}

void Game::Update(bool fire, bool mousereleased, bool mousepressed)
{
	const float DT = Application::GetElapsedSecs();

	if (intro.proceedToGame == true && osmessages.stopgame == false)
	{
		this->InputProcessing(fire, DT);

		this->player.Update(DT);
		this->bullet.Update(DT);
		this->bullet.Hit(this->player, this->enemy, this->osmessages);
		this->bullet.EnemyFire(this->enemy, DT);
		this->enemy.Update(DT);
		if (this->enemy.dead_enemies >= GDC::MAX_ENEMY_NUM)
		{
			this->osmessages.stopgame = true;
		}
		this->osmessages.Update(DT);
	}
	else if (osmessages.stopgame == true)
	{
		this->gameover.Update(mousereleased, mousepressed);
	}
	else
	{
		this->intro.Update(mousereleased, mousepressed);
	}
}

void Game::Render(sf::RenderWindow& window)
{
	if (intro.proceedToGame == true && osmessages.stopgame == false)
	{
		this->player.Render(window);
		this->bullet.Render(window);
		this->enemy.Render(window);
		this->osmessages.Render(window);
	}
	else if (osmessages.stopgame == true)
	{
		this->gameover.Render(window);
	}
	else
	{
		this->intro.Render(window);
	}
}

void Game::InputProcessing(bool fire, const float DT)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
	{
		this->player.player_velocity.x = -GDC::PLAYER_SPEED * DT;
		this->player.theplayer.move(this->player.player_velocity.x,0);
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
	{
		this->player.player_velocity.x = GDC::PLAYER_SPEED * DT;
		this->player.theplayer.move(this->player.player_velocity.x, 0);
	}

	//if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
	{
		if (fire == true)
		{
			this->bullet.Fire(this->player);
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

void Player::Update(const float DT)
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

void Bullet::Update(const float DT)
{
	thebulletblue_velocity.y = -GDC::BULLET_SPEED * DT;
	thebulletred_velocity.y = GDC::ENEMY_BULLET_SPEED * DT;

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

void Bullet::Fire(Player& player)
{
	if (activebullets[0] == false && activebullets[1] == false && activebullets[2] == false)
	{
		player.sound.setBuffer(this->shoot); player.sound.play();
		activebullets[0] = true;
		thebulletblue[0].setPosition(player.GetPlayerPosX(), GDC::PLAYER_Y_POSITION);

	}
	else if (activebullets[1] == false && activebullets[2] == false && activebullets[0] == true)
	{
		player.sound.setBuffer(this->shoot); player.sound.play();
		activebullets[1] = true;
		thebulletblue[1].setPosition(player.GetPlayerPosX(), GDC::PLAYER_Y_POSITION);
	}
	else if (activebullets[2] == false && activebullets[0] == true && activebullets[1] == true)
	{
		player.sound.setBuffer(this->shoot); player.sound.play();
		activebullets[2] = true;
		thebulletblue[2].setPosition(player.GetPlayerPosX(), GDC::PLAYER_Y_POSITION);
	}
	
}

void Bullet::EnemyFire(const Enemy& enemy, const float DT)
{
	// Average number of shots PER SECOND for ONE alive enemy.
	// Example values:
	// 0.25f -> on average one shot every 4 seconds per enemy
	// 0.5f  -> on average one shot every 2 seconds per enemy
	// 1.0f  -> on average one shot every second per enemy
	//
	// IMPORTANT:
	// This is a rate, not a probability per frame.
	const float shotsPerSecondPerEnemy = 0.25f;


	// Probability of firing THIS FRAME.
	// This makes the system FPS-independent.
	//
	// Explanation:
	// - DT is the duration of the current frame (in seconds)
	// - For small dt values, probability ≈ rate * dt
	// - Higher FPS -> smaller dt -> smaller per-frame probability
	// - Lower FPS  -> larger dt  -> larger per-frame probability
	// Result: same average firing rate regardless of FPS.
	const float p = shotsPerSecondPerEnemy * DT;


	// Static random number generator.
	// - Created once and reused every frame
	// - Much faster and more stable than recreating it every Update()
	// - std::random_device is only used once for seeding
	static std::mt19937 gen(std::random_device{}());

	// Generates random floating-point numbers in range [0.0, 1.0)
	// Used to check if a shot happens this frame
	std::uniform_real_distribution<float> dist(0.0f, 1.0f);


	// Loop over all enemy bullet slots (1 bullet slot per enemy)
	for (int i = 0; i < GDC::MAX_ACTIVE_BULLETS_ENEMY; i++)
	{
		// Skip dead enemies — they cannot shoot
		if (!enemy.isAlive[i])
			continue;

		// Skip if this enemy already has an active bullet flying
		// Prevents one enemy from spamming multiple bullets at once
		if (active_enemybullets[i])
			continue;

		// Random check:
		// - dist(gen) returns a random value in [0, 1)
		// - if it's smaller than p, the enemy fires this frame
		if (dist(gen) < p)
		{
			// Spawn the enemy bullet at the enemy's current position
			thebulletred[i].setPosition(enemy.theenemy[i].getPosition());

			// Mark this bullet as active so it will be updated and rendered
			active_enemybullets[i] = true;

			// Play shooting sound
			sound.setBuffer(shoot);
			sound.play();
		}
	}
}

void Bullet::Hit(Player& player, Enemy& enemy, OnScreenMessages& osmessages)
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

void Enemy::Update(const float DT)
{
	enemy_velocity.x = GDC::ENEMY_SPEED * var * DT;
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

void OnScreenMessages::Init(const sf::Font& font)
{
	current_life_count = 3;
	current_score = 0;

	lifes_left.setFont(font);
	lifes_left.setCharacterSize(55);
	lifes_left.setFillColor(sf::Color::White);

	score.setFont(font);
	score.setCharacterSize(60);
	score.setFillColor(sf::Color::White);
}

void OnScreenMessages::Update(const float DT)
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