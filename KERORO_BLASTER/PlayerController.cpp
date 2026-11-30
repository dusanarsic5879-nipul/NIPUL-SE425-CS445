#include "PlayerController.h"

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

	//movement
	moveSpeed = 15.0f;
	jumpForce = 25.0f;
	gravity = 50.0f;

	jumpCount = 0;

	//player sates
	grounded = false;
	shooting = false;

	//shooting cooldown: Keroro has a cool down 
	shootCooldown = 0.5f;
	shootTimer = 0.0f;

	velocity = vector3df(0, 0, 0);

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

	player->setScale(vector3df(1, 1, 1));

	player->setAnimationSpeed(24);
	player->setFrameLoop(1, 24);
	player->setLoopMode(true);
	player->setMaterialFlag(EMF_LIGHTING, false);

	return true;
}

//camera 
void PlayerController::SetCamera(ICameraSceneNode* cam) 
{
	camera = cam;
}

//Controls when its down
void PlayerController::OnKeyDown(EKEY_CODE key) 
{
	if (key < KEY_KEY_CODES_COUNT) 
	{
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
		movement -= right;
	}
	//rotate 
	if (movement.getLengthSQ() > 0) 
	{
		movement.normalize();
		player->setRotation(vector3df(0, atan2(movement.X, movement.Z) * RADTODEG, 0));
	}
	//speed
	vector3df horizontalMovement = movement * moveSpeed * deltaTime;
	player->setPosition(player->getPosition() + horizontalMovement);
}

//jump and double jump 
void PlayerController::UpdateJump(f32 deltaTime) 
{
	if (!player) 
	{
		return;
	}
	vector3df position = player->getPosition();
	//gravity 
	velocity.Y -= gravity * deltaTime;
	position.Y += velocity.Y * deltaTime;
	//ground check, temporary and add collision later
	if (position.Y <= 0) 
	{
		position.Y = 0;
		velocity.Y = 0;
		grounded = true;
		jumpCount = 0;
	}
	player->setPosition(position);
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

	f32 angle = direction.Y * DEGTORAD;
	//the bullet spawns in front of Keroro 
	vector3df forward(sin(angle), 0, cos(angle));

	vector3df spawnPosition = player->getPosition();

	spawnPosition += forward * 3.0f;
	spawnPosition.Y += 1.5;

	//create Bullet 
	Bullet* bullet = new Bullet(smgr, spawnPosition, forward);
	//store the bullet so it can be updated 
	bullets.push_back(bullet);
	shooting = true;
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
		player->setFrameLoop(1, 24);
		break;
	case RUN:
		player->setFrameLoop(25, 48);
		break;
	case JUMP:
		player->setFrameLoop(49, 72);
	case SHOOT:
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
	UpdateMovement(deltaTime);
	UpdateJump(deltaTime);
	UpdateShooting(deltaTime);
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
	shooting = false;
}
//animation helper to return Keroro animated scene node 
IAnimatedMeshSceneNode* PlayerController::GetPlayer()
{
	return player;
}