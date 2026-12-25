#include <irrlicht.h>
#include "PlayerController.h"
#include "GameManager.h"
#include "Menu.h"

using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;

class GameEventReceiver :public IEventReceiver
{
private:
		PlayerController* controller;
		Menu* menu;
		GameManager* gameManager;

		MenuAction menuAction;
		bool enterPressed;

public:
	GameEventReceiver()
	{
		controller = nullptr;
		menu = nullptr;
		gameManager = nullptr;

		menuAction = MENU_ACTION_NONE;
		enterPressed = false;
	}

	void SetController(PlayerController* playerController) 
	{
		controller = playerController;
	}
	void SetMenu(Menu* menuSystem) 
	{
		menu = menuSystem;
	}
	void SetGameManager(GameManager* manager) 
	{
		gameManager = manager;
	}
	MenuAction GetMenuAction()
	{
		MenuAction action = menuAction;
		menuAction = MENU_ACTION_NONE;
		return action;
	}
	bool ConsumeEnterPressed() 
	{
		bool pressed = enterPressed;
		enterPressed = false;
		return pressed;
	}

	virtual bool OnEvent(const irr::SEvent& event) 
	{
		//Menu events 
		if (menu) 
		{
			MenuAction action = menu->HandleEvent(event);

			if (action != MENU_ACTION_NONE) 
			{
				menuAction = action;
			}
		}
		//keyboard events 
		if (event.EventType == EET_KEY_INPUT_EVENT) 
		{
			if (event.KeyInput.PressedDown)
			{
				if (event.KeyInput.Key == KEY_RETURN) 
				{
					enterPressed = true;
				}
				//stage 1 mission selection 
				if (gameManager && gameManager->GetGameState() == PLAYING && gameManager->GetCurrentStage() == 1)
				{
					if (event.KeyInput.Key == KEY_KEY_1)
					{
						gameManager->SetMission(MISSION_DARK);
					}
					else if (event.KeyInput.Key == KEY_KEY_2)
					{
						gameManager->SetMission(MISSION_HERO);
					}
					else if (event.KeyInput.Key == KEY_KEY_3)
					{
						gameManager->SetMission(MISSION_NETURAL);
					}
				}
				//controller keyboard
				if (controller)
				{
					controller->OnKeyDown(event.KeyInput.Key);
				}
			}
			else 
			{
				if (controller) 
				{
					controller->OnKeyUp(event.KeyInput.Key);
				}
			}
			
		}
		//Mouse events 
		if (event.EventType == EET_MOUSE_INPUT_EVENT) 
		{
			if (!controller) 
			{
				return false;
			}
			if(event.MouseInput.Event==EMIE_LMOUSE_PRESSED_DOWN)
			{
				controller->OnKeyDown(KEY_LBUTTON);
			}
			else if (event.MouseInput.Event == EMIE_LMOUSE_LEFT_UP) 
			{
				controller->OnKeyUp(KEY_LBUTTON);
			}
			if (event.MouseInput.Event == EMIE_RMOUSE_PRESSED_DOWN) 
			{
				controller->OnRightMouseDown();
			}
			else if (event.MouseInput.Event == EMIE_RMOUSE_LEFT_UP) 
			{
				controller->OnRightMouseUp();
			}

			if (event.MouseInput.Event == EMIE_MOUSE_MOVED) 
			{
				controller->OnMouseMove(event.MouseInput.X, event.MouseInput.Y);
			}
		}
		return false;
	}
	
};

void AddStageCollision(ISceneNode* node, IMetaTriangleSelector* metaSelector, ISceneManager* smgr) 
{
	if (!node) 
	{
		return;
	}
	//Spawn marker has no collision
	bool isMarker = (node->getName() == "KeroPoint");
	IMeshSceneNode* meshNode = dynamic_cast<IMeshSceneNode*>(node);
	if (!isMarker && meshNode && meshNode->getMesh()) 
	{
		ITriangleSelector* selector = smgr->createTriangleSelector(meshNode->getMesh(), meshNode);
		if (selector) 
		{
			metaSelector->addTriangleSelector(selector);
			selector->drop();
		}
	}
	//checking child nodes 
	const list<ISceneNode*>& children = node->getChildren();
	for (auto it = children.begin(); it != children.end(); ++it) 
	{
		AddStageCollision(*it, metaSelector, smgr);
	}
}

//load current stage 
bool LoadCurrentStage(IrrlichtDevice* device, GameManager& gameManager, GameEventReceiver& receiver, PlayerController*& playerController, ICameraSceneNode*& camera) 
{
	ISceneManager* smgr = device->getSceneManager();
	IVideoDriver* driver = device->getVideoDriver();

	//Load the stage scene 
	if (!smgr->loadScene(gameManager.GetStagePath())) 
	{
		gameManager.StageLoaded(false);
		return false;
	}

	//create collision selector 
	IMetaTriangleSelector* metaSelector = smgr->createMetaTriangleSelector();
	if (!metaSelector) 
	{
		gameManager.StageLoaded(false);
		return false;
	}

	//Collect stage collision geometry
	AddStageCollision(smgr->getRootSceneNode(), metaSelector, smgr);
	//Find Keroro's spawn 
	ISceneNode* keroPoint = smgr->getSceneNodeFromName("KeroPoint");
	if (!keroPoint) 
	{
		metaSelector->drop();
		gameManager.StageLoaded(false);
		return false;
	}
	vector3df spawnPosition = keroPoint->getPosition();
    
	//Create Camera
	camera = smgr->addCameraSceneNode(nullptr, vector3df(0, 10, -15), vector3df(0, 0, 0));
	if (!camera) 
	{
		metaSelector->drop();
		gameManager.StageLoaded(false);
		return false;
	}
	camera->setFOV(65.0f * DEGTORAD);

	//create Keroro's controller 
	playerController = new PlayerController(smgr, driver, smgr->getSceneCollisionManager());
    
	receiver.SetController(playerController);

	//Load Keroro 
	if (!playerController->LoadPlayer("Resources/KERORO2.b3d", spawnPosition)) 
	{
		receiver.SetController(nullptr);
		delete playerController;
		playerController = nullptr;

		metaSelector->drop();
		gameManager.StageLoaded(false);
		return false;
	}
	//Keroro world collision
	playerController->SetWorldCollision(metaSelector);
	metaSelector->drop();

	//Connect camera 
	playerController->SetCamera(camera);
	/*
	* 
	* STAGE 1 LOGIC GOES HERE AND CONNECTION TO STAGE1.CPP
	*/
	gameManager.StageLoaded(true);
	return true;
}

//main
int main() 
{
	GameEventReceiver receiver;
	

	IrrlichtDevice* device = createDevice(EDT_OPENGL, dimension2d<u32>(1280, 720), 32, false, false, true, &receiver);

	if (!device) 
	{
		return 1;
	}

	device->setWindowCaption(L"KERORO PANG BLASTER");

	IVideoDriver* driver = device->getVideoDriver();
	ISceneManager* smgr = device->getSceneManager();
	IGUIEnvironment* gui = device->getGUIEnvironment();


	//CREATE MAIN SYSTEMS
	GameManager gameManager;
	Menu menu(gui, driver);

	receiver.SetMenu(&menu);
	receiver.SetGameManager(&gameManager);

	PlayerController* playerController = nullptr;
	ICameraSceneNode* camera = nullptr;

	//SPLASH SCREEN
	menu.ShowSplash();
	gameManager.SetGameState(SPLASH_SCREEN);

	u32 splashStartTime = device->getTimer()->getTime();

	//GAME LOOP
	u32 previousTime = device->getTimer()->getTime();

	while (device->run()) 
	{
		u32 currentTime = device->getTimer()->getTime();
		f32 deltaTime = (currentTime - previousTime) / 1000.0f;
		previousTime = currentTime;

		if (deltaTime > 0.05f) 
		{
			deltaTime = 0.05f;
		}
		//SPLASH SCREEN
		if (gameManager.GetGameState() == SPLASH_SCREEN) 
		{
			if (currentTime - splashStartTime >= 5000) 
			{
				menu.ShowMainMenu();
				gameManager.SetGameState(MAIN_MENU);
			}
		}

		//MAIN MENU
		if (gameManager.GetGameState() == MAIN_MENU) 
		{
			MenuAction action = receiver.GetMenuAction();
			if (action == MENU_ACTION_NEWGAME) 
			{
				gameManager.StartNewGame();
				//show Stage 1 story 
				menu.ShowBriefing(
					1,
					L"20XX\n"
					L"Planet Pekopon has became a target for an invasio by a space race Keron\n"
					L"Lead by it's leder Sergant Keroro, and his platoon: Major Kururu, Corporal Giroro, Lance Corporal Zeroro and private Tamama\n"
					L"KERORO:GERO,GERO,GERO. Time to begun our invasion...Though...I kinda don't want to...\n"
					L"GIRORO:SERGANT! Now is not the time to act lazy we have to begin our invasion\n"
					L"TAMAMA: Yeah, let's go Sergant-san\n"
					L"NOW GO FORTH KERORO AND CHOOSE YOUR DESTINY!\n"
				);
				gameManager.SetGameState(STAGE_BRIEING);
			}
			else if (action == MENU_ACTION_CONTINUE) 
			{
				//SAVE MANAGER WILL HANDLE THIS
			}
			else if (action == MENU_ACTION_EXIT) 
			{
				device->closeDevice();
			}
		}

		//STAGE BRIEFIENG
		if (gameManager.GetGameState() == STAGE_BRIEING) 
		{
			if (receiver.ConsumeEnterPressed()) 
			{
				gameManager.SetGameState(LOADING_STAGE);
			}
		}

		//LOAD STAGE
		if (gameManager.GetGameState() == LOADING_STAGE) 
		{
			menu.Clear();
			if (!LoadCurrentStage(device, gameManager, receiver, playerController, camera)) 
			{
				//Stage loading failed 
				menu.ShowMainMenu();
				gameManager.SetGameState(MAIN_MENU);
			}
			else 
			{
				menu.ShowHUD();
			}
		}

		//GAMEPLAY
		if (gameManager.GetGameState() == PLAYING) 
		{
			gameManager.Update(deltaTime);

			if (playerController) 
			{
				playerController->Update(deltaTime);
				playerController->UpdateCamera();
			}
			//update hud
			menu.UpdateHUD(
				gameManager.GetLives(),
				gameManager.GetObjectiveText(),
				gameManager.GetObjectiveProgress(),
				gameManager.GetObjectiveTarget(),
				gameManager.GetMission(),
				gameManager.GetRemainingTime(),
				false
			);
		}
		//DRAW
		driver->beginScene(true, true, SColor(255, 100, 150, 200));
		smgr->drawAll();
		gui->drawAll();
		driver->endScene();
	}
	//CLEANUP
	receiver.SetController(nullptr);
	if (playerController) 
	{
		delete playerController;
		playerController = nullptr;
	}
	device->drop();
	return 0;
}