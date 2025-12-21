#pragma once
#include <glm/glm.hpp>
#include <vector>
#include "animation.h"
#include <SDL3/SDL.h>

// Finite state machine to manage player state
enum class PlayerState
{
	idle, running, jumping
};

enum class BulletState
{
	moving, colliding, inactive
};

enum class EnemyState
{
	shambling, damaged, dead
};

struct PlayerData
{
	PlayerState state;
	Timer weaponTimer;

	PlayerData() : weaponTimer(0.1f)
	{
		state = PlayerState::idle;
	}
};

struct LevelData {};

struct EnemyData 
{
	EnemyState state;
	Timer damagedTimer;
	int healthPoints;
	EnemyData() : state(EnemyState::shambling), damagedTimer(0.5f)
	{
		healthPoints = 100;
	}
};

struct BulletData
{
	BulletState state;
	BulletData() : state(BulletState::moving)
	{
	}
};

union ObjectData
{
	PlayerData player;
	LevelData level;
	EnemyData enemy;
	BulletData bullet;
};

// Use to differentiate objects within the game
enum class ObjectType
{
	player, level, enemy, bullet
};

struct GameObject
{
	ObjectType type;
	ObjectData data;
	glm::vec2 position, velocity, acceleration;
	float direction;
	float maxSpeedX;
	std::vector<Animation> animations;
	int currentAnimation;
	SDL_Texture* texture;
	bool dynamic; // to denote what objects to be affected by gravity
	bool grounded; // denote if player is on the ground
	SDL_FRect collider; // defines x and y coordinates relative to our TILE AND width and height of COLLIDABLE area of sprite
	Timer flashTimer; // time an object is highlighted during a flash interval
	bool shouldFlash;
	int spriteFrame;

	GameObject() : data{ .level = LevelData() }, collider{ 0 }, flashTimer(0.05f)
	{
		type = ObjectType::level;
		direction = 1; // dictates whether the player goes left or right (-1 or 1, respectively)
		maxSpeedX = 0; // max velocity in the X-axis
		position = velocity = acceleration = glm::vec2(0);
		currentAnimation = -1; // no animation at the moment (-1)
		dynamic = false;
		grounded = false;
		shouldFlash = false;
		spriteFrame = 1;
	}
};