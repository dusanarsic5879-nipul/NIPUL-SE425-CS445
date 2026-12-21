#include "Menu.h"
#include <cwchar>

Menu::Menu(IGUIEnvironment* guiEnvironment, IVideoDriver* videoDriver) 
{
	gui = guiEnvironment;
	driver = videoDriver;
	hudText = nullptr;
	livesText = nullptr;
	KeroroIcon = nullptr;
}

//TRACK ELEMENTS
void Menu::TrackElement(IGUIElement* element) 
{
	if (element)
	{
		displayElements.push_back(element);
	}
}

//LOAD TEXTURE
ITexture* Menu::LoadTexture(const char* path) 
{
	return driver->getTexture(path);
}

//CLEAR CURRENT DISPLAY
void Menu::Clear() 
{
	//Remove all elements created by menu. reveared order is better to avoid parent-chid issues
	for (int i = (int)displayElements.size() - 1; i >= 0; i--) 
	{
		if (displayElements[i]) 
		{
			displayElements[i]->remove();
		}
	}
	displayElements.clear();

	//reset pointers because the elements are gone
	hudText = nullptr;
	livesText = nullptr;
	KeroroIcon = nullptr;
}

//SPLASH SCREEN
void Menu::ShowSplash()
{
	Clear();

	dimension2du screen = driver->getScreenSize();

	ITexture* background = LoadTexture("Resources/titlebackground.jpg");

	if (background) 
	{
		IGUIImage* backgroundImage = gui->addImage(rect<s32>(0,0,screen.Width,screen.Height),nullptr,-1,L"");

		backgroundImage->setImage(background);
		backgroundImage->setScaleImage(true);
		TrackElement(backgroundImage);

	}

	//NIPUL
	ITexture* logo = LoadTexture("Resources/nipulLogo.png");

	if (logo) 
	{
		dimension2du logoSize = logo->getSize();

		s32 logoX = (screen.Width - logoSize.Width) / 2;
		s32 logoY = (screen.Height - logoSize.Height) / 2;

		IGUIImage* logoImage = gui->addImage(logo, position2di(logoX, logoY));

		TrackElement(logoImage);

		//Text under the logo 
		s32 textWidth = 300;
		s32 textHeight = 30;
		s32 padding = 20;

		s32 textX = (screen.Width - textWidth) / 2;
		s32 textY = logoY + logoSize.Height + padding;

		IGUIStaticText* splashText = gui->addStaticText(L"DEVELOPED BY:DUSAN ARSIC", rect<s32>(textX, textY, textX + textWidth, textY + textHeight), false, false);
		IGUIFont* largeFont = gui->getFont("Resources/Fonts/KFont.png");
		if (largeFont) 
		{
			splashText->setOverrideFont(largeFont);
		}

		splashText->setTextAlignment(EGUIA_CENTER, EGUIA_CENTER);
		splashText->setOverrideColor(SColor(255, 255, 255, 255));
		TrackElement(splashText);
	}

	

}
//MAIN MENU
void Menu::ShowMainMenu() 
{
	Clear();

	dimension2du screen = driver->getScreenSize();

	s32 screenWidth = screen.Width;
	s32 screenHeight = screen.Height;

	//background
	ITexture* background = LoadTexture("Resources/MainMenu.jpg");

	if (background) 
	{
		IGUIImage* backgroundImage = gui->addImage(rect<s32>(0,0,screenWidth,screenHeight),nullptr,-1,L"");

		backgroundImage->setImage(background);
		backgroundImage->setScaleImage(true);
		TrackElement(backgroundImage);
	}
	//title 
	ITexture* logo = LoadTexture("Resources/logo.png");

	if (logo) 
	{
		dimension2du logoSize = logo->getSize();

		s32 logoWidth = 850;
		s32 logoHeight = (logoSize.Height * logoWidth) / logoSize.Width;

		s32 logoX = (screenWidth - logoWidth) / 2;
		s32 logoY = 35;

		IGUIImage* logoImage = gui->addImage(rect<s32>(logoX, logoY, logoX + logoWidth, logoY + logoHeight));

		logoImage->setImage(logo);
		logoImage->setScaleImage(true);
		TrackElement(logoImage);
	}

	//Buttons dimensions
	
	s32 buttonWidth = screenWidth / 4;
	s32 buttonHeight = screenHeight / 12;

	s32 buttonX = (screenWidth - buttonWidth) / 2;

	s32 firstButtonY = screenHeight / 2;
	s32 spacing = buttonHeight + 15;

	//Start button
	IGUIButton* startButton = gui->addButton(rect<s32>(buttonX, firstButtonY, buttonX + buttonWidth, firstButtonY + buttonHeight), nullptr, 100, L"");
	ITexture* StartTexture = LoadTexture("Resources/StartButton.png");
	if (StartTexture) 
	{
		startButton->setImage(StartTexture);
		startButton->setScaleImage(true);
	}
	
	TrackElement(startButton);

	//Continue button
	s32 continueY = firstButtonY + spacing;
	IGUIButton* continueButton = gui->addButton(rect<s32>(buttonX, continueY, buttonX + buttonWidth, continueY + buttonHeight), nullptr, 101, L"");
	ITexture* continueTexture = LoadTexture("Resources/continueButton.png");
	if (continueTexture) 
	{
		continueButton->setImage(continueTexture);
		continueButton->setScaleImage(true);
	}
	
	TrackElement(continueButton);

	//Exit Button
	s32 exitY = continueY + spacing;
	IGUIButton* exitButton = gui->addButton(rect<s32>(buttonX, exitY, buttonX + buttonWidth, exitY + buttonHeight), nullptr, 102, L"");
	ITexture* exitTexture = LoadTexture("Resources/exitButton.png");
	if (exitTexture) 
	{
		exitButton->setImage(exitTexture);
		exitButton->setScaleImage(true);
	}
	
	TrackElement(exitButton);

	
}
//STAGE BRIEFING, STORY DESCRIPTION
void Menu::ShowBriefing(int stage, const wchar_t* storyText) 
{
	Clear();

	dimension2du screen = driver->getScreenSize();
	IGUIFont* briefingFont = gui->getFont("Resources/Fonts/Kfont.png");

	//background 
	ITexture* background = LoadTexture("Resources/kerobrief.jpg");
	if (background) 
	{
		IGUIImage* backgroundImage = gui->addImage(rect<s32>(0, 0, screen.Width, screen.Height), nullptr, -1, L"");
		backgroundImage->setImage(background);
		backgroundImage->setScaleImage(true);
		TrackElement(backgroundImage);
	}

	//stage titles 
	const wchar_t* stageTitle = L"STAGE";

	switch (stage) 
	{
	case 1:
		stageTitle = L"STAGE 1-TOKYO,MINATO CITY";
		break;
	case 2:
		stageTitle = L"STAGE 2-PEKOPON CYBER GRID";
		break;
	case 3:
		stageTitle = L"STAGE 2-OKU,NISHIZAWA BORDER";
		break;
	case 4:
		stageTitle = L"STAGE 2-TOKYO,GINZA";
		break;
	}
	IGUIStaticText* title = gui->addStaticText(stageTitle, rect<s32>(screen.Width / 5, screen.Height / 5, screen.Width * 4 / 5, screen.Height / 5 + 60), false, true);
	if (briefingFont)
	{
		title->setOverrideFont(briefingFont);
	}
	title->setTextAlignment(EGUIA_UPPERLEFT, EGUIA_UPPERLEFT);
	title->setOverrideColor(SColor(255, 255, 255, 255));
	TrackElement(title);

	//Story Text 
	IGUIStaticText* story = gui->addStaticText(storyText, rect<s32>(screen.Width / 5, screen.Height / 3, screen.Width * 4 / 5, screen.Height * 3 / 4), false, true);
	if (briefingFont)
	{
		story->setOverrideFont(briefingFont);
	}
	story->setTextAlignment(EGUIA_CENTER, EGUIA_CENTER);
	story->setOverrideColor(SColor(255, 255, 255, 255));
	TrackElement(story);

	//Continue to Stage 
	IGUIStaticText* instruction = gui->addStaticText(L"Press ENTER to continue", rect<s32>(screen.Width / 4, screen.Height * 4 / 5, screen.Width * 3 / 4, screen.Height * 4 / 5 + 40), false, true);
	if (briefingFont)
	{
		instruction->setOverrideFont(briefingFont);
	}
	instruction->setOverrideColor(SColor(255, 255, 255, 255));
	TrackElement(instruction);


}

//HUD
void Menu::ShowHUD()
{
	Clear();
	dimension2du screen = driver->getScreenSize();

	IGUIFont* largeFont = gui->getFont("Resources/Fonts/KFont.png");

	//objective-upper left 
	hudText = gui->addStaticText(L"", rect<s32>(15, 15, screen.Width / 2, 150), false, true);
	if (largeFont)
	{
		hudText->setOverrideFont(largeFont);
	}
	hudText->setBackgroundColor(SColor(150, 0, 0, 0));
	hudText->setOverrideColor(SColor(255, 255, 255, 255));
	TrackElement(hudText);

	//lives
	s32 iconWidth = 65;
	s32 iconHeight = 65;
	s32 margin = 25;
	s32 iconX = screen.Width - iconWidth - margin;
	s32 iconY = 15;

	livesText = gui->addStaticText(L"3", rect<s32>(iconX - 55, iconY + 10, iconX - 10, iconY + 55), false, true);
	if (largeFont)
	{
		livesText->setOverrideFont(largeFont);
	}
	livesText->setOverrideColor(SColor(255, 255, 255, 255));

	livesText->setTextAlignment(EGUIA_CENTER, EGUIA_CENTER);
	TrackElement(livesText);

	//icon
	ITexture* iconTexture = LoadTexture("Resources/icon.png");
	if (iconTexture) 
	{
		KeroroIcon = gui->addImage(rect<s32>(iconX, iconY, iconX + iconWidth, iconY + iconHeight), nullptr, -1, L"");
		KeroroIcon->setImage(iconTexture);
		KeroroIcon->setScaleImage(true);
		TrackElement(KeroroIcon);
	}

}

//UPDATE HUD
void Menu::UpdateHUD(int lives, const wchar_t* objective, int progress, int target, MissionType mission, f32 remainingTime, bool timerEnabled) 
{
	//update lives 
	if (livesText) 
	{
		wchar_t livesBuffer[16];
		swprintf(livesBuffer, 16, L"%d", lives);
		livesText->setText(livesBuffer);
	}
	if (!hudText) 
	{
		return;
	}
	//Mission name
	const wchar_t* missionName = L"NEUTRAL";

	switch (mission)
	{
	case MISSION_DARK:
		missionName = L"DARK";
		break;
	case MISSION_HERO:
		missionName = L"HERO";
		break;
	case MISSION_NETURAL:
		missionName = L"NEUTRAL";
		break;
	}
	//progress
	wchar_t hudBuffer[512];
	if (target > 0 && timerEnabled) 
	{
		swprintf(hudBuffer, 512, L"MISSION: %s\n" L"OBJECTIVE: %s\n" L"PROGRESS:%d/%d\n" L"TIME:%.0f", missionName, objective, progress, target, remainingTime);
	}
	else if (target > 0) 
	{
		swprintf(hudBuffer, 512, L"MISSION: %s\n" L"OBJECTIVE: %s\n" L"PROGRESS:%d/%d", missionName, objective, progress, target);
	}
	else 
	{
		swprintf(hudBuffer, 512, L"MISSION: %s\n" L"OBJECTIVE: %s", missionName, objective);
	}
	hudText->setText(hudBuffer);
}

//MENU INPUT
MenuAction Menu::HandleEvent(const SEvent& event)
{
	if (event.EventType != EET_GUI_EVENT) 
	{
		return MENU_ACTION_NONE;
	}
	if (event.GUIEvent.EventType != EGET_BUTTON_CLICKED) 
	{
		return MENU_ACTION_NONE;
	}

	s32 id = event.GUIEvent.Caller->getID();

	switch (id) 
	{
	case 100:
		return MENU_ACTION_NEWGAME;

	case 101:
		return MENU_ACTION_CONTINUE;
	case 102:
		return MENU_ACTION_EXIT;
	default:
		return MENU_ACTION_NONE;
	}
}