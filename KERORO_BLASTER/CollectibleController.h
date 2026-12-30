#pragma once

#include <irrlicht.h>
#include <vector>

using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace std;

class GameManager;

class CollectibleController 
{
private:
	struct Collectible 
	{
		ISceneNode* node;
		bool collected;
		bool extraLife;
	};
	struct Friend 
	{
		IAnimatedMeshSceneNode* node;
		bool rescued;
	};

	ISceneManager* smgr;
	IAnimatedMeshSceneNode* player;
	GameManager* gameManager;

	vector<Collectible> collectibles;
	vector<Friend> friends;

	f32 collectionDistance;

	void UpdateCollectibles();
	void UpdateFriends();
public:
	CollectibleController(ISceneManager* sceneManager);

	void SetPlayer(IAnimatedMeshSceneNode* playerNode);
	void SetGameManager(GameManager* manager);

	//register an ordinary story collectible
	bool AddCollectible(const c8* objectName);
	//register an extra life object
	bool AddExtraLife(const c8* objectName);
	//Chiyos friends
	bool AddFriend(const path& modelPath, const c8* markerName);

	void Update(f32 deltaTime);

	int GetCollectedCount();
	int GetExtraLifeCount();
	int GetRescuedFriendCount();

	void Clear();

};