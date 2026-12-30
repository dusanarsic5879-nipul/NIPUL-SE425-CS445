#include "CollectibleController.h"
#include "GameManager.h"

CollectibleController::CollectibleController(ISceneManager* sceneManager) 
{
	smgr = sceneManager;
	player = nullptr;
	gameManager = nullptr;

	collectionDistance = 2.5f;

}
void CollectibleController::SetPlayer(IAnimatedMeshSceneNode* playerNode) 
{
	player = playerNode;
}
void CollectibleController::SetGameManager(GameManager* manager) 
{
	gameManager = manager;
}

bool CollectibleController::AddCollectible(const c8* objectName) 
{
	//Load object
	ISceneNode* object = smgr->getSceneNodeFromName(objectName);
	if (!object) 
	{
		return false;
	}
	Collectible collectible;
	
	collectible.node = object;
	collectible.collected = false;
	collectible.extraLife = false;

	collectibles.push_back(collectible);

	return true;
}
bool CollectibleController::AddExtraLife(const c8* objectName) 
{
	//Find the extra life object 
	ISceneNode* object = smgr->getSceneNodeFromName(objectName);

	if (!object) 
	{
		return false;
	}

	Collectible collectible;

	collectible.node = object;
	collectible.collected = false;
	collectible.extraLife = true;

	collectibles.push_back(collectible);
	
	return true;
}
bool CollectibleController::AddFriend(const path& modelPath, const c8* markerName) 
{
	//Find the friend 
	ISceneNode* marker = smgr->getSceneNodeFromName(markerName);
	if (!marker) 
	{
		return false;
	}
	//Load the friends model.
	IAnimatedMesh* mesh = smgr->getMesh(modelPath);
	if (!mesh) 
	{
		return false;
	}
	IAnimatedMeshSceneNode* friendNode = smgr->addAnimatedMeshSceneNode(mesh);
	if (!friendNode) 
	{
		return false;
	}
	friendNode->setPosition(marker->getPosition());
	friendNode->setScale(vector3df(3, 3, 3));
	friendNode->setMaterialFlag(EMF_LIGHTING, false);
	//idle
	friendNode->setLoopMode(true);
	friendNode->setAnimationSpeed(24.0f);
	//Hide the marker after
	marker->setVisible(false);

	Friend friendNPC;
	friendNPC.node = friendNode;
	friendNPC.rescued = false;

	friends.push_back(friendNPC);

	return true;
}

void CollectibleController::UpdateCollectibles() 
{
	if (!player) 
	{
		return;
	}
	vector3df playerPosition = player->getPosition();
	for (unsigned int i = 0; i < collectibles.size(); i++) 
	{
		Collectible& collectible = collectibles[i];
		if (collectible.collected || !collectible.node) 
		{
			continue;
		}

		vector3df difference = collectible.node->getPosition() - playerPosition;

		//Ignore height
		difference.Y = 0.0f;

		if (difference.getLength() <= collectionDistance) 
		{
			collectible.collected = true;
			//extra life if its an 1up
			if (collectible.extraLife && gameManager) 
			{
				gameManager->AddLife();
			}

			collectible.node->setVisible(false);
		}
	}
}

void CollectibleController::UpdateFriends() 
{
	if (!player) 
	{
		return;
	}

	vector3df playerPosition = player->getPosition();

	for (unsigned int i = 0; i < friends.size(); i++) 
	{
		Friend& friendNPC = friends[i];

		if (friendNPC.rescued || !friendNPC.node) 
		{
			continue;
		}

		vector3df difference = friendNPC.node->getPosition() - playerPosition;

		//ignore height 
		difference.Y = 0.0f;

		if (difference.getLength() <= collectionDistance) 
		{
			friendNPC.rescued = true;

			//this friend was rescued
			friendNPC.node->setVisible(false);
		}
	}
}

void CollectibleController::Update(f32 deltaTime) 
{
	if (!player) 
	{
		return;
	}
	UpdateCollectibles();
	UpdateFriends();
}

int CollectibleController::GetCollectedCount() 
{
	int count = 0;
	for (unsigned int i = 0; i < collectibles.size(); i++) 
	{
		//extra lives do not count towards item objectives
		if (collectibles[i].collected && !collectibles[i].extraLife) 
		{
			count++;
		}
	}
	return count;
}

int CollectibleController::GetExtraLifeCount() 
{
	int count = 0;
	for (unsigned int i = 0; i < collectibles.size(); i++) 
	{
		if (collectibles[i].collected && collectibles[i].extraLife) 
		{
			count++;
		}
	}
	return count;
}
int CollectibleController::GetRescuedFriendCount() 
{
	int count = 0;
	for (unsigned int i = 0; i < friends.size(); i++) 
	{
		if (friends[i].rescued) 
		{
			count++;
		}
	}
	return count;
}

void CollectibleController::Clear() 
{
	//Remove the character models loaded by this controller 
	for (unsigned int i = 0; i < friends.size(); i++) 
	{
		if (friends[i].node) 
		{
			friends[i].node->remove();
			friends[i].node = nullptr;
		}
	}

	//Restore objects in case the scene is reused 
	for (unsigned int i = 0; i < collectibles.size(); i++) 
	{
		if (collectibles[i].node) 
		{
			collectibles[i].node->setVisible(true);
		}
	}
	collectibles.clear();
	friends.clear();
}