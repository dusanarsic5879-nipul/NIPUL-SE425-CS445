#include <irrlicht.h>
#include "PlayerController.h"
//#include "PlayerController.cpp"


using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;

class GameEventReceiver :public irr::IEventReceiver
{
private:
		PlayerController* controller;
public:
	GameEventReceiver() :controller(nullptr)
	{
		
	}

	void SetController(PlayerController* playerController) 
	{
		controller = playerController;
	}

	virtual bool OnEvent(const irr::SEvent& event) 
	{
		if (!controller )
		{
			return false;
		}
		if (event.EventType == irr::EET_KEY_INPUT_EVENT)
		{
			if (event.KeyInput.PressedDown)
			{
				controller->OnKeyDown(event.KeyInput.Key);
			}
			else
			{
				controller->OnKeyUp(event.KeyInput.Key);
			}
			
		}

		if (event.EventType == EET_MOUSE_INPUT_EVENT)
		{
			if (event.MouseInput.Event == irr::EMIE_LMOUSE_PRESSED_DOWN)
			{
				controller->OnKeyDown(irr::KEY_LBUTTON);
			}
			if (event.MouseInput.Event == irr::EMIE_LMOUSE_LEFT_UP)
			{
				controller->OnKeyUp(irr::KEY_LBUTTON);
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
	//mesh checker
	IMeshSceneNode* meshNode = dynamic_cast<IMeshSceneNode*>(node);

	if (meshNode && meshNode->getMesh()) 
	{
		ITriangleSelector* selector = smgr->createTriangleSelector(meshNode->getMesh(), meshNode);

		if (selector) 
		{
			metaSelector->addTriangleSelector(selector);
			selector->drop();
		}
	}

	//checking nodes 
	const list<ISceneNode*>& children = node->getChildren();

	for (auto it = children.begin(); it != children.end(); ++it) 
	{
		AddStageCollision(*it, metaSelector, smgr);
	}
}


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


	//LOAD STAGE

	if (!smgr->loadScene("Resources/test_stage.irr")) 
	{
		device->drop();
		return 1;
	}
	//CREATE COLLISION SELECTOR
	IMetaTriangleSelector* metaSelector = smgr->createMetaTriangleSelector();

	//COLLECT COLLISION GEOMETRY
	AddStageCollision(smgr->getRootSceneNode(), metaSelector, smgr);

	//CREATE CAMERA
	ICameraSceneNode* camera = smgr->addCameraSceneNode(nullptr,vector3df(0, 10, -15),vector3df(0, 0, 0));
	camera->setFOV(65.0f * DEGTORAD);

	//CREATE KERORO
	PlayerController playerController(smgr, driver, smgr->getSceneCollisionManager());
	receiver.SetController(&playerController);

	//SPAWN KERORO
	ISceneNode* keroPoint = smgr->getSceneNodeFromName("KeroPoint");

	if (!keroPoint) 
	{
		device->drop();
		return 1;
	}
	vector3df spawnPosition = keroPoint->getPosition();

	if (!playerController.LoadPlayer("Resources/KERORO2.b3d", spawnPosition)) 
	{
		device->drop();
		return 1;
	}
	//give Keroro collision
	playerController.SetWorldCollision(metaSelector);
	metaSelector->drop();
	playerController.SetCamera(camera);


	//GAME LOOP
	u32 previousTime = device->getTimer()->getTime();
	int lastFPS = -1;

	while (device->run()) 
	{
		u32 currentTime = device->getTimer()->getTime();
		f32 deltaTime = (currentTime - previousTime) / 1000.0f;
		previousTime = currentTime;

		if (deltaTime > 0.05f) 
		{
			deltaTime = 0.05f;
		}

		playerController.Update(deltaTime);

		//camera follow 
		if (playerController.GetPlayer()) 
		{
			vector3df playerPosition = playerController.GetPlayer()->getPosition();

			camera->setPosition(playerPosition + vector3df(0.0f, 3.8f, -7.5f));
			camera->setTarget(playerPosition + vector3df(0.0f, 2.5f, 4.0f));

			camera->updateAbsolutePosition();
			
			
		}
		//draw scene 
		driver->beginScene(true, true, SColor(255, 100, 150, 200));
		smgr->drawAll();
		gui->drawAll();
		

		driver->endScene();


		int fps = driver->getFPS();

		if (lastFPS != fps) 
		{
			stringw str = L"KERORO PANG BLASTER[";
			str += driver->getName();
			str += L"] FPS: ";
			str += fps;

			device->setWindowCaption(str.c_str());

			lastFPS = fps;
		}
	}

	device->drop();
	return 0;
}