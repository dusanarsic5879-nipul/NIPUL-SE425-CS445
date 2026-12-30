#pragma once

#include <irrlicht.h>
#include <vector>
#include "PlayerController.h"

using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace std;
using namespace io;

class GameManager;

class EnemyController 
{ 
private:
	struct Enemy 
	{
		IAnimatedMeshSceneNode* node;
		bool dead;
		int animationState;
	};
	ISceneManager* smgr;
	PlayerController* playerController;
	GameManager* gameManager;

	vector<Enemy> enemies;

	f32 moveSpeed;
	f32 attackDistance;
	f32 bulletHitDistance;

	f32 damageCooldown;
	f32 damageTimer;

	void UpdateEnemy(Enemy& enemy, f32 deltaTime);
	void UpdateAnimation(Enemy& enemy, bool moving);
	bool CheckBulletHit(Enemy& enemy);
	

public:
	EnemyController(ISceneManager* sceneManager);

	void SetPlayer(PlayerController* player);
	void SetGameManager(GameManager* manager);

	bool AddEnemy(const path& modelPath, const c8* markerName);

	void Update(f32 deltaTime);
	void Clear();
};