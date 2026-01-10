#pragma once
#include "SFML/Graphics.hpp"
#include <SFML/Audio.hpp>
#include "Application.h"
#include "Intro.h"
#include "GameOver.h"
#include <string>
#include <assert.h>

//dimensions in 2D that are whole numbers
struct Vec2i
{
	int x, y;
};

//dimensions in 2D that are floating point numbers
struct Vec2f
{
	float x, y;
};

namespace GDC
{
	const Vec2i SCREEN_RES{ 1200,800 };
	const float PLAYER_SPEED{300.f};
	const float BULLET_SPEED{600.f};
	const float ENEMY_BULLET_SPEED{ 400.f };
	const float ENEMY_SPEED{20.f};
	const int PLAYER_Y_POSITION{ GDC::SCREEN_RES.y - (GDC::SCREEN_RES.y / 6) };
	const int UNIT{50};
	const int MAX_ENEMY_NUM{30};
	const int MAX_ACTIVE_BULLETS{3};
	const int MAX_ACTIVE_BULLETS_ENEMY{GDC::MAX_ENEMY_NUM};
	
}

class Intro;
class GameOver;
class OnScreenMessages;
class Player;
class Bullet;
class Enemy;


class Player
{
private:
	sf::Texture playerTex;

public:
	sf::Sound sound;
	sf::SoundBuffer playerexplosion;
	bool playerisalive = true;
	sf::Vector2f player_velocity;
	sf::RectangleShape theplayer;

	void Init();
	void Update(const float DT);
	void Render(sf::RenderWindow&);
	void KeepInScreenBoundary();
	float GetPlayerPosX();
};


class Bullet
{
private:
	int counter = 0;
	sf::Vector2f position;
	sf::Vector2f enemybulletposition;
	sf::Texture bulletblueTex;
	sf::Texture bulletredTex;

public:
	sf::Sound sound;
	sf::SoundBuffer shoot;
	bool active_enemybullets[GDC::MAX_ACTIVE_BULLETS_ENEMY];
	bool activebullets[GDC::MAX_ACTIVE_BULLETS];
	sf::RectangleShape thebulletblue[GDC::MAX_ACTIVE_BULLETS];
	sf::Vector2f thebulletblue_velocity;
	sf::RectangleShape thebulletred[GDC::MAX_ACTIVE_BULLETS_ENEMY];
	sf::Vector2f thebulletred_velocity;

	void Init();
	void Update(const float DT);
	void Render(sf::RenderWindow&);
	void Fire(Player& player);
	void EnemyFire(const Enemy& enemy, const float DT);
	void Hit(Player& player, Enemy& enemy, OnScreenMessages& osmessages);
	void KeepInScreenBoundary();
};

class Enemy
{
private:
	sf::Vector2f position[GDC::MAX_ENEMY_NUM];
	sf::Texture enemyTex;
	sf::Vector2f enemy_velocity;
	float var = 1;
	int jump;
	bool hitright = false;
	bool hitleft = false;

public:
	int dead_enemies = 0;
	sf::Sound sound;
	sf::SoundBuffer enemyexplosion;
	bool isAlive[GDC::MAX_ENEMY_NUM];
	sf::RectangleShape theenemy[GDC::MAX_ENEMY_NUM];

	void Init();
	void Update(const float DT);
	void Render(sf::RenderWindow&);
	void KeepInScreenBoundary();
};

class OnScreenMessages
{
private:
	std::string currentscore;
	std::string currentlifes;
	sf::Text score;
	sf::Text lifes_left;
public:
	bool stopgame = false;
	int current_score;
	int current_life_count;
	void Init(const sf::Font& font);
	void Update(const float DT);
	void Render(sf::RenderWindow&);

};

class Game
{
private:
	Intro intro;
	GameOver gameover;
	OnScreenMessages osmessages;
	Player player;
	Bullet bullet;
	Enemy enemy;

public:
	int state = 0; //states of the game. state 0 intro. state 1 game. state 2 gameover.
	void Init();
	void Update(bool fire, bool mousereleased, bool mousepressed);
	void Render(sf::RenderWindow&);
	void InputProcessing(bool fire, const float DT);
};