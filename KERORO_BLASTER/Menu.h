#pragma once
#include <irrlicht.h>
#include <vector>
#include "GameManager.h"

using namespace irr;
using namespace core;
using namespace video;
using namespace gui;
using namespace std;

//MENU
enum MenuAction
{
	MENU_ACTION_NONE,
	MENU_ACTION_NEWGAME,
	MENU_ACTION_CONTINUE,
	MENU_ACTION_EXIT
};

class Menu 
{
private:
	IGUIEnvironment* gui;
	IVideoDriver* driver;

	//keeps the elements and allows to get rid of them
	vector<IGUIElement*> displayElements;

	//HUD text
	IGUIStaticText* hudText;
	IGUIStaticText* livesText;
	IGUIImage* KeroroIcon;
	//adds an element to the list so clear can remove it
	void TrackElement(IGUIElement* element);

	//loads the menu texture 
	ITexture* LoadTexture(const char* path);

public:
	Menu(IGUIEnvironment* guiEnvironment, IVideoDriver* videoDriver);

	//remove the current display elements 
	void Clear();

	//screens
	void ShowSplash();
	void ShowMainMenu();
	void ShowBriefing(int stage, const wchar_t* objective);

	//HUD
	void ShowHUD();

	void UpdateHUD(int lives, const wchar_t* objective, int progress, int target, MissionType mission, f32 remainingTime, bool timerEnabled);

	//INPUT 
	MenuAction HandleEvent(const SEvent& event);
};