#include "PlayerController.h"
#include <cmath>


PlayerController::PlayerController(
	ISceneManager* sceneManager,
	IVideoDriver* videoDriver,
	ISceneCollisionManager* collision
) 
{
	//Irrlicht systems
	smgr = sceneManager;
	driver = videoDriver;
	collisionManager = collision;

	player = nullptr;
	camera = nullptr;
	collisionAnimator = nullptr;


	//movement
	moveSpeed = 50.0f;
	jumpForce = 66.0f;
	gravity = 90.0f;
	verticalVelocity = 0.0f;

	jumpCount = 0;
	jumpRequested = false;

	//player sates
	grounded = true;
	shooting = false;

	//shooting cooldown: Keroro has a cool down 
	shootCooldown = 0.5f;
	shootTimer = 0.0f;
	shootAnimatorTimer = 0.0f;

	movement = vector3df(0, 0, 0);

	//camera settings
	cameraYaw = 0.0f;
	cameraPitch = 10.0f;
	cameraDistance = 8.5f;

	rightMouseDown = false;
	mousePositionInitialized = false;

	lastMouseX = 0;
	lastMouseY = 0;

	//animation
	currentAnimation = IDLE;

	//keyboard not pressed 
	for (int i = 0; i < KEY_KEY_CODES_COUNT; i++) 
	{
		keys[i] = false;
	}
}
//Destructor 
PlayerController::~PlayerController() 
{
	//Delete bullet 
	for (Bullet* bullet : bullets) 
	{
		delete bullet;
	}

	bullets.clear();

	
}

//load keroro model 
bool PlayerController::LoadPlayer(const io::path& modelPath, const vector3df& spawnPosition) 
{
	IAnimatedMesh* mesh = smgr->getMesh(modelPath);
	if (!mesh) 
	{
		return false;
	}

	player = smgr->addAnimatedMeshSceneNode(mesh);
	if (!player) 
	{
		return false;
	}

	//keropoint in cc  
	player->setPosition(spawnPosition);

	player->setScale(vector3df(3,3,3));

	player->setAnimationSpeed(24);
	player->setFrameLoop(1, 24);
	player->setLoopMode(true);
	player->setMaterialFlag(EMF_LIGHTING, false);

	//load Textures
	ITexture* texture0 = driver->getTexture("Resources/keroroT/acmat_0_Diffuse.png");
	ITexture* texture1 = driver->getTexture("Resources/keroroT/acmat_1_Diffuse.png");
	ITexture* texture2 = driver->getTexture("Resources/keroroT/acmat_2_Diffuse.png");

	if (player->getMaterialCount() >= 3) 
	{
		player->getMaterial(0).setTexture(0, texture0);
		player->getMaterial(1).setTexture(0, texture1);
		player->getMaterial(2).setTexture(0, texture2);
	}


	
	return true;
}

//camera 
void PlayerController::SetCamera(ICameraSceneNode* cam) 
{
	camera = cam;
}

//World collision 
void PlayerController::SetWorldCollision(ITriangleSelector* selector) 
{
	if (!player || !selector) 
	{
		return;
	}

	
	//radius for the platform this is adjustable 
	vector3df radius(1.0f, 2.0f, 1.0f);
	//gravity 
	vector3df gravityVector(0, -0.08f, 0);

	//collision ellipsoid 
	vector3df translation(0, 1.521f, 0);
	
	collisionAnimator = smgr->createCollisionResponseAnimator(selector, player, radius, gravityVector, translation);
	if (collisionAnimator) 
	{
		player->addAnimator(collisionAnimator);

		//the player node retains the animator
		collisionAnimator->drop();
	}

}


//Controls when its down
void PlayerController::OnKeyDown(EKEY_CODE key) 
{
	if (key < KEY_KEY_CODES_COUNT) 
	{
		//request jump once per Space press 
		if (key == KEY_SPACE && !keys[key])
		{
			jumpRequested = true;
		}
		keys[key] = true;
	}
}

void PlayerController::OnKeyUp(EKEY_CODE key) 
{
	if (key < KEY_KEY_CODES_COUNT) 
	{
		keys[key] = false;
	}
}

void PlayerController::OnRightMouseDown() 
{
	rightMouseDown = true;
	mousePositionInitialized = false;
}

void PlayerController::OnRightMouseUp() 
{
	rightMouseDown = false;
	mousePositionInitialized = false;
}
void PlayerController::OnMouseMove(s32 x, s32 y)
{
	if (!rightMouseDown) 
	{
		return;
	}

	if (!mousePositionInitialized)
	{
		lastMouseX = x;
		lastMouseY = y;
		mousePositionInitialized = true;
		return;
	}

	s32 deltaX = x - lastMouseX;
	s32 deltaY = y - lastMouseY;

	lastMouseX = x;
	lastMouseY = y;

	//sensitivity
	cameraYaw += deltaX * 0.3f;
	cameraPitch -= deltaY * 0.3f;

	//vertical limits
	if (cameraPitch > 60.0f) 
	{
		cameraPitch = 60.0f;
	}

	if (cameraPitch < -10.0f) 
	{
		cameraPitch = -10.0f;
	}
}

//update kamera position and rotation 
void PlayerController::UpdateCamera() 
{
	if (!player || !camera) 
	{
		return;
	}

	vector3df playerPosition = player->getPosition();

	f32 yaw = cameraYaw * DEGTORAD;
	f32 pitch = cameraPitch * DEGTORAD;

	f32 horizontalDistance = cameraDistance * cosf(pitch);

	vector3df cameraOffset(sinf(yaw) * horizontalDistance, cameraDistance * sinf(pitch), -cosf(yaw) * horizontalDistance);
	vector3df targetPosition = playerPosition + vector3df(0, 2.5f, 0);
	camera->setPosition(targetPosition + cameraOffset);
	camera->setTarget(targetPosition);
	camera->updateAbsolutePosition();
}
//Keroro movement
void PlayerController::UpdateMovement(f32 deltaTime) 
{
	if (!player || !camera) 
	{
		return;
	}
	vector3df forward = camera->getTarget() - camera->getPosition();
	forward.Y = 0;
	forward.normalize();
	vector3df right = forward.crossProduct(vector3df(0, 1, 0));
	right.normalize();
	movement.set(0, 0, 0);
	if (keys[KEY_KEY_W]) 
	{
		movement += forward;
	}
	if (keys[KEY_KEY_S]) 
	{
		movement -= forward;
	}
	if (keys[KEY_KEY_D]) 
	{
		movement -= right;
	}
	if (keys[KEY_KEY_A])
	{
		movement += right;
	}
	//rotate 
	if (movement.getLengthSQ() > 0) 
	{
		movement.normalize();
		f32 rotationOffset = 180.0f;
		f32 angle = (atan2(movement.X, movement.Z) * RADTODEG + rotationOffset);
		player->setRotation(vector3df(0, angle, 0));
	}
	//speed
	vector3df horizontalMovement = movement * moveSpeed * deltaTime;
	player->setPosition(player->getPosition() + horizontalMovement);
}


//jump and double jump 
void PlayerController::UpdateJump(f32 deltaTime)
{
	if (!player || !collisionAnimator)
		return;

	// Request jump
	if (jumpRequested)
	{
		if (jumpCount < maxJumps)
		{
			verticalVelocity = jumpForce;
			jumpCount++;
			grounded = false;
		}

		jumpRequested = false;
	}

	// Apply gravity manually
	verticalVelocity -= gravity * deltaTime;

	// Apply vertical movement
	vector3df pos = player->getPosition();
	pos.Y += verticalVelocity * deltaTime;
	player->setPosition(pos);

	// Detect whether the collision animator considers
	bool falling = collisionAnimator->isFalling();

	if (!falling && verticalVelocity <= 0.0f)
	{
		grounded = true;
		verticalVelocity = 0.0f;
		jumpCount = 0;
	}
	else
	{
		grounded = true ? false : false;
	}
}



//shooting
void PlayerController::UpdateShooting(f32 deltaTime) 
{
	shootTimer -= deltaTime;
	if (shootTimer < 0)
	{
		shootTimer = 0;
	}
	//shoot if the timer is finished 
	if (keys[KEY_LBUTTON] && shootTimer <= 0) 
	{
		Shoot();
		//reset the cooldown 
		shootTimer = shootCooldown;
	}
}

//Bullet spawn 
void PlayerController::Shoot() 
{
	if (!player) 
	{
		return;
	}
	vector3df direction = player->getRotation();
	f32 angle = (direction.Y-180.0f) * DEGTORAD;
	//the bullet spawns in front of Keroro 
	vector3df forward(sin(angle), 0, cos(angle));

	vector3df spawnPosition = player->getPosition();

	spawnPosition += forward * 3.0f;
	spawnPosition.Y += 1.5;

	//create Bullet 
	Bullet* bullet = new Bullet(smgr, spawnPosition, forward);
	//store the bullet so it can be updated 
	bullets.push_back(bullet);

	shootAnimatorTimer = 1.0f;
	shooting = true;

	currentAnimation = IDLE;
}

//Get bullets 
vector<Bullet*>& PlayerController::GetBullets() 
{
	return bullets;
}

//animation 
void PlayerController::UpdateAnimation() 
{
	if (!player) 
	{
		return;
	}
	PlayerAnimation newAnimation; 
	if (shooting) 
	{
		newAnimation = SHOOT;
	}
	else if (!grounded) 
	{
		newAnimation = JUMP;
	}
	else if (movement.getLengthSQ() > 0)
	{
		newAnimation = RUN;
	}
	else 
	{
		newAnimation = IDLE;
	}

	if (newAnimation == currentAnimation) 
	{
		return;
	}
	currentAnimation = newAnimation;

	//frames 
	switch (currentAnimation) 
	{
	case IDLE:
		player->setAnimationSpeed(24);
		player->setLoopMode(true);
		player->setFrameLoop(1, 23);
		break;
	case RUN:
		player->setAnimationSpeed(30);
		player->setLoopMode(true);
		player->setFrameLoop(25, 47);
		break;
	case JUMP:
		player->setAnimationSpeed(18);
		player->setLoopMode(true);
		player->setFrameLoop(49, 72);
		break;
	case SHOOT:
		player->setAnimationSpeed(24);
		player->setLoopMode(false);
		player->setFrameLoop(73, 96);
		break;
	}
}

//update, calls every frame from main 
void PlayerController::Update(f32 deltaTime) 
{
	if (!player) 
	{
		return;
	}
	//update shoot animation
	if (shootAnimatorTimer > 0.0f) 
	{
		shootAnimatorTimer -= deltaTime;

		if (shootAnimatorTimer < 0.0f) 
		{
			shootAnimatorTimer = 0.0f;
		}
	}
	UpdateMovement(deltaTime);
	UpdateJump(deltaTime);
	UpdateShooting(deltaTime);
	shooting = (shootAnimatorTimer > 0.0f);

	UpdateAnimation();
	//update every bullet 
	for (auto it = bullets.begin(); it != bullets.end();) 
	{
		(*it)->Update(deltaTime);

		//check if Bullet is dead 
		if ((*it)->IsDead()) 
		{
			delete *it;
			it = bullets.erase(it);
		}
		else
		{
			++it;
		}
	}
	//shooting = false;
}
//animation helper to return Keroro animated scene node 
IAnimatedMeshSceneNode* PlayerController::GetPlayer()
{
	return player;
}