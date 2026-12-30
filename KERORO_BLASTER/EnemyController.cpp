#include "EnemyController.h"
#include "GameManager.h"

#include <cmath>

using namespace io;

EnemyController::EnemyController(ISceneManager* sceneManager) 
{
	smgr = sceneManager;
	playerController = nullptr;
	gameManager = nullptr;

	moveSpeed = 20.0f;
	attackDistance = 2.0f;
	bulletHitDistance = 2.0f;

	damageCooldown = 1.5f;
	damageTimer = 0.0f;

}

void EnemyController::SetPlayer(PlayerController* player) 
{
	playerController = player;
}
void EnemyController::SetGameManager(GameManager* manager) 
{
	gameManager = manager;

}

bool EnemyController::AddEnemy(const path& modelPath, const c8* markerName) 
{
	//Coppercube spawn maker 
	ISceneNode* marker = smgr->getSceneNodeFromName(markerName);

	if (!marker) 
	{
		return false;
	}
	//load the model 
	IAnimatedMesh* mesh = smgr->getMesh(modelPath);
	if (!mesh) 
	{
		return false;
	}

	IAnimatedMeshSceneNode* enemyNode = smgr->addAnimatedMeshSceneNode(mesh);
	if (!enemyNode) 
	{
		return false;
	}
	enemyNode->setPosition(marker->getPosition());
	enemyNode->setScale(vector3df(3,3,3));

	enemyNode->setMaterialFlag(EMF_LIGHTING, false);
	enemyNode->setLoopMode(true);
	enemyNode->setFrameLoop(1, 23);
	enemyNode->setAnimationSpeed(24.0f);

	marker->setVisible(false);

	Enemy enemy;
	enemy.node = enemyNode;
	enemy.dead = false;
	enemy.animationState = 0;
	enemies.push_back(enemy);

	return true;

}

void EnemyController::UpdateAnimation(Enemy& enemy, bool moving)
{
	if (enemy.node)
	{
		return;
	}
	//0= idle, 1=run 
	int newState = moving ? 1 : 0;
	if (enemy.animationState == newState)
	{
		return;
	}
	enemy.animationState = newState;
	if (moving)
	{
		enemy.node->setFrameLoop(25, 47);
		enemy.node->setAnimationSpeed(30.0f);
	}
	else
	{
		enemy.node->setFrameLoop(1, 23);
		enemy.node->setAnimationSpeed(24.0f);
	}

}
bool EnemyController::CheckBulletHit(Enemy& enemy) 
{
	if (!playerController || !enemy.node) 
	{
		return false;
	}
	vector<Bullet*>& bullets = playerController->GetBullets();

	for (unsigned int i = 0; i < bullets.size(); i++) 
	{
		Bullet* bullet = bullets[i];

		if (!bullet || bullet->IsDead()) 
		{
			continue;
		}
		vector3df difference = bullet->GetPosition() - enemy.node->getPosition();

		if (difference.getLength() <= bulletHitDistance) 
		{
			//Destroy the bullet 
			bullet->Destroy();

			//Destroy the enemy
			enemy.dead = true;
			enemy.node->remove();
			enemy.node = nullptr;

			return true;
		}
	}
	return false;

}

void EnemyController::UpdateEnemy(Enemy& enemy, f32 deltaTime) 
{
	if (!enemy.node || enemy.dead || !playerController) 
	{
		return;
	}
	IAnimatedMeshSceneNode* player = playerController->GetPlayer();

	if (!player) 
	{
		return;
	}

	//Check whether Keroros bullet hit the enemy 
	if (CheckBulletHit(enemy)) 
	{
		return;
	}
	vector3df enemyPosition = enemy.node->getPosition();
	vector3df playerPosition = player->getPosition();

	//only chase on the x/z plane 
	vector3df direction = playerPosition - enemyPosition;
	direction.Y = 0.0f;

	f32 distance = direction.getLength();

	if (distance > attackDistance) 
	{
		//Move towards Keroro
		direction.normalize();

		enemyPosition += direction * moveSpeed * deltaTime;
		enemy.node->setPosition(enemyPosition);
		//Rotate when chase 
		f32 angle = atan2(direction.X, direction.Z) * RADTODEG;
		enemy.node->setRotation(vector3df(0, angle, 0));

		UpdateAnimation(enemy, true);
	}
	else 
	{
		//Enemy stops and returns to idle 
		UpdateAnimation(enemy, false);
		//Keroro is close enough to be attacked 
		if (damageTimer <= 0.0f && gameManager) 
		{
			gameManager->LoseLife();
			damageTimer = damageCooldown;
		}
	}
}

void EnemyController::Update(f32 deltaTime) 
{
	//Update the damage cooldown
	if (damageTimer > 0.0f) 
	{
		damageTimer -= deltaTime;

		if (damageTimer < 0.0f) 
		{
			damageTimer = 0.0f;
		}
	}
	//update every enemy
	for (unsigned int i = 0; i < enemies.size(); i++) 
	{
		UpdateEnemy(enemies[i], deltaTime);
	}

}

void EnemyController::Clear() 
{
	for (unsigned int i = 0; i < enemies.size(); i++) 
	{
		if (enemies[i].node) 
		{
			enemies[i].node->remove();
			enemies[i].node = nullptr;
		}
	}
	enemies.clear();
	damageTimer = 0.0f;

}