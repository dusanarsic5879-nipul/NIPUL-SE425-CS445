#include "Bullet.h";

Bullet::Bullet(ISceneManager* sceneManager, vector3df position, vector3df direction) 
{
	//making the bullet object
	smgr = sceneManager;
	this->direction = direction;
	this->direction.normalize();
	speed = 40.0f;
	lifetime = 3.0f;
	dead = false;

	node = smgr->addSphereSceneNode(0.25f, 8, nullptr, -1, position);
	if (node) 
	{
		node->setMaterialFlag(EMF_LIGHTING, false);
		node->getMaterial(0).DiffuseColor = SColor(255, 0, 0, 0);
	}
	else 
	{
		dead = true;
	}

}
//node remover
Bullet::~Bullet() 
{
	if (node) 
	{
		node->remove();
	}
}

void Bullet::Update(f32 deltaTime) 
{
	if (dead || !node) 
	{
		return;
	}
	vector3df position = node->getPosition();
	position += direction * speed * deltaTime;

	node->setPosition(position);
	
	lifetime -= deltaTime;
	if (lifetime <= 0) 
	{
		dead = true;
	}
}

bool Bullet::IsDead() 
{
	return dead;
}

vector3df Bullet::GetPosition() 
{
	if (node) 
    {
		return node->getPosition();
    }

	return vector3df(0, 0, 0);
}

void Bullet::Destroy() 
{
	dead = true;
}