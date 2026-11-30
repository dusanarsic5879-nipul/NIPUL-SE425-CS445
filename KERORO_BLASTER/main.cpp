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

	virtual bool onEvent(const irr::SEvent& event) 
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

int main() 
{
	GameEventReceiver receiver;

	IrrlichtDevice* device = createDevice(EDT_OPENGL, dimension2d<u32>(1280, 720), 32, false, false, false, &receiver);

	if (!device) 
	{
		return 1;
	}

	device->setWindowCaption(L"KERORO PANG BLASTER");

	IVideoDriver* driver = device->getVideoDriver();
	ISceneManager* smgr = device->getSceneManager();
	IGUIEnvironment* gui = device->getGUIEnvironment();
}