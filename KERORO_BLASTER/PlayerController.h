#pragma once
#include <irrlicht.h>
#include <vector>
#include "Bullet.h"

using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;
using namespace std;

class PlayerController 
{
private:

	IAnimatedMeshSceneNode* player;
	ISceneManager* smgr;
	IVideoDriver* driver;
	ISceneCollisionManager* collisionManager;
	ICameraSceneNode* camera;
	//ISceneNodeAnimator* gravityAnimator;
	ISceneNodeAnimatorCollisionResponse* collisionAnimator;
	vector<Bullet*> bullets; //This is multiple bullets so vector
	vector3df movement;
	
	

	f32 moveSpeed;//f32 is used for these, literaly float
	f32 jumpForce;
	f32 gravity;
	f32 verticalVelocity;

	//Jumping and count for double jump
	int jumpCount;
	const int maxJumps = 2;
	bool jumpRequested;

	bool grounded;
	bool shooting;

	//shootig
	f32 shootCooldown;
	f32 shootTimer;
	f32 shootAnimatorTimer;

	//keyboard inputs ALL 256
	bool keys[KEY_KEY_CODES_COUNT];

	//camera rotation
	f32 cameraYaw;
	f32 cameraPitch;
	f32 cameraDistance;

	bool rightMouseDown;
	bool mousePositionInitialized;

	s32 lastMouseX;
	s32 lastMouseY;

	enum PlayerAnimation 
	{
		IDLE,
		RUN,
		JUMP,
		SHOOT
	};

	PlayerAnimation currentAnimation;

	void UpdateMovement(f32 deltaTime);
	void UpdateJump(f32 deltaTime);
	void UpdateShooting(f32 deltaTime);
	void UpdateAnimation();

public:
	PlayerController(ISceneManager* sceneManager, IVideoDriver* videoDriver, ISceneCollisionManager* collision);

	~PlayerController();

	bool LoadPlayer(const io::path& modelPath, const vector3df& spawnPosition);

	void SetCamera(ICameraSceneNode* cam);
	void SetWorldCollision(ITriangleSelector* selector);

	void Update(f32 deltaTime);

	void OnKeyDown(EKEY_CODE key);
	void OnKeyUp(EKEY_CODE key);
	
	void OnMouseMove(s32 x, s32 y);
	void OnRightMouseDown();
	void OnRightMouseUp();

	//camera 
	void UpdateCamera();

	void Shoot();
	vector<Bullet*>& GetBullets();
	IAnimatedMeshSceneNode* GetPlayer();


};



