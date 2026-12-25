#include "NPCController.h"
#include <cmath>

//Constructor 
NPCController::NPCController(ISceneManager* sceneManager, IVideoDriver* videoDriver) 
{
	smgr = sceneManager;
	driver = videoDriver;

	player = nullptr;
	worldSelector = nullptr;

	selectedNPC = -1;
	selectedChoice = 3;
	selectionChanged = false;

	//Distance at which the NPC can be approached 
	interactionDistance = 5.0f;

	//Distance the follower has from Keroro 
	followDistance = 3.0f;

	//NPC movement speed 
	followSpeed = 12.0f;

	//NPC jumping settings
	jumpForce = 50.0f;
	gravity = 90.0f;
}
//Destructor
NPCController::~NPCController()
{
	Clear();

	//Release the selector reference retained by this controller 
	if (worldSelector) 
	{
		worldSelector->drop();
		worldSelector = nullptr;
	}
}

//Set Keroros node 
void NPCController::SetPlayer(IAnimatedMeshSceneNode* playerNode) 
{
	player = playerNode;
}

//Set the world collision selector 
void NPCController::SetWorldCollision(ITriangleSelector* selector) 
{
	if (worldSelector) 
	{
		worldSelector->drop();
		worldSelector = nullptr;
    }
	worldSelector = selector;

	if (worldSelector) 
	{
		//Keep our own reference to the selector 
		worldSelector->grab();
	}
}

//Load an NPC
bool NPCController::AddNPC(const path& modelPath, const c8* markerName, int selection) 
{
    //Only selections 1 and 2 are valid 
	if (selection != 1 && selection != 2) 
	{
		return false;
	}

	//Find the NPCs spawn 
	ISceneNode* marker = smgr->getSceneNodeFromName(markerName);
	if (!marker) 
	{
		return false;
	}

	//Load the NPCs model
	IAnimatedMesh* mesh = smgr->getMesh(modelPath);
	if (!mesh) 
	{
		return false;
	}

	//Create the NPC scene Node 
	IAnimatedMeshSceneNode* node = smgr->addAnimatedMeshSceneNode(mesh);
	if (!node) 
	{
		return false;
	}
	//Place the NPC at the marker 
	vector3df spawnPosition = marker->getPosition();
	node->setPosition(spawnPosition);

	node->setScale(vector3df(3, 3, 3));

	//set the inital idle animation 
	node->setAnimationSpeed(24);
	node->setFrameLoop(1, 23);
	node->setLoopMode(true);
	node->setMaterialFlag(EMF_LIGHTING, false);

	NPC npc;
	npc.node = node;
	npc.spawnPosition = spawnPosition;
	npc.selection = selection;
	npc.recruited = false;
	npc.wasInRange = false;
	npc.verticalVelocity = 0.0f;
	npc.jumpCount = 0;
	npc.grounded = true;

	//animationstate:0 idle, 1 run, 2 jump 
	npc.animationState = 0;

	npc.jumpCooldown = 0.0f;
	npc.collisionAnimator = nullptr;

	//Give the NPC collision with the stage 
	if (worldSelector) 
	{
		vector3df radius(1.0f, 2.0f, 1.0f);
		vector3df gravityVector(0, -0.08f, 0);
		vector3df translation(0, 1.521f, 0);

		npc.collisionAnimator = smgr->createCollisionResponseAnimator(worldSelector, node, radius, gravityVector, translation);
		if (npc.collisionAnimator) 
		{
			node->addAnimator(npc.collisionAnimator);
			npc.collisionAnimator->drop();
		}

	}
	//store the NPC 
	npcs.push_back(npc);
	marker->setVisible(false);
	return true;
}

//Find an NPC using its selection number 
int NPCController::FindNPC(int selection) 
{
	for (int i = 0; i < (int)npcs.size(); i++) 
	{
		if (npcs[i].selection == selection) 
		{
			return i;
		}
    }
	return -1;
}

//Recruit an NPC when Keroro approaches it 
void NPCController::RecruitNPC(int selection) 
{
	int npcIndex = FindNPC(selection);

	if (npcIndex == -1) 
	{
		return;
	}
	//Do not recruit an NPC more than once 
	if (npcs[npcIndex].recruited) 
	{
		return;
	}
	//Mark this NPC as recruited
	npcs[npcIndex].recruited = true;
	//the newly recruited NPC immediately becomes the follower
	SelectNPC(selection);
}
//Select an already recruited NPC or Neutral
void NPCController::SelectNPC(int selection) 
{
	//Neutral means no NPC follows Keroro
	if (selection == 3) 
	{
		//already Neutral
		if (selectedNPC == -1) 
		{
			return;
		}
		//hide the previous follower 
		npcs[selectedNPC].node->setVisible(false);

		selectedNPC = -1;
		selectedChoice = 3;
		selectionChanged = true;
		return;
	}
	//find the npc assigned to this selection
	int newNPC = FindNPC(selection);
	if (newNPC == -1) 
	{
		return;
	}

	//cannot select an NPC that Keroro has not recruited 
	if (!npcs[newNPC].recruited) 
	{
		return;
	}

	//If this NPC is already following do nothing
	if (selectedNPC == newNPC) 
	{
		return;
	}

	//Hide the previous follower 
	if (selectedNPC != -1) 
	{
		npcs[selectedNPC].node->setVisible(false);
	}

	//show the new follower
	npcs[selectedNPC].node->setVisible(true);
	selectedNPC = newNPC;
	selectedChoice = selection;
	selectionChanged = true;
}

//Keyboard controls 
void NPCController::OnKeyDown(EKEY_CODE key) 
{
   //number 1 selectes the first npc 
	if (key == KEY_KEY_1) 
	{
		SelectNPC(1);
	}
	//Number 2 selectes the second npc 
	else if (key == KEY_KEY_2) 
	{
		SelectNPC(2);
	}
	//Number 3 netural 
	else if (key == KEY_KEY_3) 
	{
		SelectNPC(3);
	}
}

//Update 
void NPCController::Update(f32 deltaTime) 
{
	if (!player) 
	{
		return;
	}

	//check if keroro has approached an NPC
	for (int i = 0; i < (int)npcs.size(); i++) 
	{
		NPC& npc = npcs[i];
		//Only NPCs that have not been recruited can be approached 
		if (npc.recruited) 
		{
			continue;
		}
		vector3df difference = player->getPosition() - npc.node->getPosition();
		//Ignore verticak distance for interaction
		difference.Y = 0.0f;
		f32 distance = difference.getLength();
		bool inRange = distance <= interactionDistance;

		//Recruit the npc when Keroro enters the interaction range 
		if (inRange && !npc.wasInRange) 
		{
			RecruitNPC(npc.selection);
		}
		npc.wasInRange = inRange;
	}
	//Update the currently selected follower
	if (selectedNPC != -1) 
	{
		UpdateNPC(npcs[selectedNPC], deltaTime);
	}
}

//Update NPCs movement
void NPCController::UpdateNPC(NPC& npc, f32 deltaTime) 
{ 
	if (!npc.node || !player) 
	{
		return;
	}

	vector3df npcPosition = npc.node->getPosition();
	vector3df playerPosition = player->getPosition();

	//Calculate the horizontal distance to Keroro 
	vector3df direction = playerPosition - npcPosition;
	direction.Y = 0.0f;
	f32 distance = direction.getLength();
	bool moving = false;

	//Follow Keroro 
	if (distance > followDistance) 
	{
		direction.normalize();
		//Move to Keroro
		npcPosition += direction * followSpeed * deltaTime;
		
		npc.node->setPosition(npcPosition);
		//Rotate the npc 
		f32 angle = atan2(direction.X, direction.Z) * RADTODEG + 180.0f;
		npc.node->setRotation(vector3df(0, angle, 0));
		moving = true;
	}
	//make the npc jump when Keroro is above it 
	npc.jumpCooldown -= deltaTime;
	if (npc.jumpCooldown < 0.0f) 
	{
		npc.jumpCooldown = 0.0f;
	}
	if (npc.grounded && playerPosition.Y > npc.node->getPosition().Y + 1.2f && distance < 8.0f && npc.jumpCooldown <= 0.0f) 
	{
		npc.verticalVelocity = jumpForce;
		npc.grounded = false;
		npc.jumpCooldown = 1.0f;
	}
	//Update vertical movement
	UpdateJump(npc, deltaTime);
	UpdateAnimation(npc, moving);
}

//Update NPC jumping
void NPCController::UpdateJump(NPC& npc, f32 deltaTime) 
{
	if (!npc.node) 
	{
		return;
	}
	//Check whether the collision animator reports the npc is falling
	if (npc.collisionAnimator) 
	{
		npc.grounded = !npc.collisionAnimator->isFalling();
	}
	if (npc.grounded && npc.verticalVelocity <= 0.0f) 
	{
		npc.verticalVelocity = 0.0f;
	}
	else 
	{
		//apply gravity 
		npc.verticalVelocity -= gravity * deltaTime;
		//apply vertical movement
		vector3df position = npc.node->getPosition();
		position.Y += npc.verticalVelocity * deltaTime;
		npc.node->setPosition(position);
	}

}

//Update NPC animation
void NPCController::UpdateAnimation(NPC& npc, bool moving) 
{
	if (!npc.node) 
	{
		return;
	}
	int newAnimation = 0;

	if (!npc.grounded) 
	{
		newAnimation = 2;
	}
	else if (moving) 
	{
		newAnimation = 1;
	}
	else 
	{
		newAnimation = 0;
	}
	//Do not restart an animation every frame 
	if (newAnimation == npc.animationState) 
	{
		return;
	}
	npc.animationState = newAnimation;

	switch (newAnimation) 
	{
	case 0:
		//idle
		npc.node->setAnimationSpeed(24);
		npc.node->setLoopMode(true);
		npc.node->setFrameLoop(1, 23);
		break;
	case 1:
		//Run 
		npc.node->setAnimationSpeed(30);
		npc.node->setLoopMode(true);
		npc.node->setFrameLoop(25, 47);
		break;
	case 2:
		npc.node->setAnimationSpeed(18);
		npc.node->setLoopMode(true);
		npc.node->setFrameLoop(49, 72);
		break;
	}

}
//main helpers
//return the currently selected choice 
int NPCController::GetSelectedChoice() 
{
	return selectedChoice;
}

//Check if the selection changed
bool NPCController::HasSelectionChanged() 
{
	return selectionChanged;

}

//Reset selection change 
void NPCController::ResetSelectionChanged() 
{
	selectionChanged = false;

}
//Remove registered NPCs
void NPCController::Clear() 
{
	//Remove all npc scene nodes
	for (auto& npc : npcs) 
	{
		if (npc.node) 
		{
			npc.node->remove();
			npc.node = nullptr;
		}
	}
	npcs.clear();
	selectedNPC = -1;
	selectedChoice = 3;
	selectionChanged = false;

}