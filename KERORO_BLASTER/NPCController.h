#pragma once

#include<irrlicht.h>
#include<vector>

using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace std;
using namespace io;

class NPCController 
{
private:
	//NPC info
	struct NPC 
	{
		IAnimatedMeshSceneNode* node;
		//spawn
		vector3df spawnPosition;
		//keyboard selection for npcs mission
		int selection;
		//Has Keroro approached and recruited the NPC
		bool recruited;
		//Keroro is currently inside the NPCs range
		bool wasInRange;
		//vertical movement for jumping
		f32 verticalVelocity;
		//Number of jumps currently performed 
		int jumpCount;
		bool grounded;
		//animation state 
		int animationState;
		//prevents the npc from jumping continouosly
		f32 jumpCooldown;
		//Collision animator 
		ISceneNodeAnimatorCollisionResponse* collisionAnimator;

	};

	ISceneManager* smgr;
	IVideoDriver* driver;

	//Keroros node 
	IAnimatedMeshSceneNode* player;

	//World collision used by NPCs
	ITriangleSelector* worldSelector;

	vector<NPC> npcs;

	//currently selected follow npc 
	int selectedNPC;
	// 1=first NPC, 2=second NPC
	int selectedChoice;
	//True when selection changes 
	bool selectionChanged;

	//NPC behaviour settings 
	f32 interactionDistance;
	f32 followDistance;
	f32 followSpeed;

	f32 jumpForce;
	f32 gravity;

	//Find an NPC using its selection number
	int FindNPC(int selection);

	//Recruit an NPC when Keroro approaches it 
	void RecruitNPC(int selection);

	//Select an NPC or Neutral
	void SelectNPC(int selection);

	//Update NPC movement and animation 
	void UpdateNPC(NPC& npc, f32 deltaTime);

	//Update NPC jumping 
	void UpdateJump(NPC& npc, f32 deltaTime);

	//Update NPC animation
	void UpdateAnimation(NPC& npc, bool moving);

public:
	NPCController(ISceneManager* sceneManager, IVideoDriver* videoDriver);

	~NPCController();

	//Set Keroros node 
	void SetPlayer(IAnimatedMeshSceneNode* playerNode);
	//Set the world collision selector 
	void SetWorldCollision(ITriangleSelector* selector);
	//Load and register an NPC 
	bool AddNPC(const path& modelPath, const c8* markerName, int selection);
	//Keyboard controls for selecting NPCs
	void OnKeyDown(EKEY_CODE key);
	//Called every frame from main
	void Update(f32 deltaTime);
	//Return the currently selected choice 
	int GetSelectedChoice();
	//Check wheteher the selection changed 
	bool HasSelectionChanged();
	//Reset selection-change notification
	void ResetSelectionChanged();
	//Remove registered NPCs
	void Clear();
};