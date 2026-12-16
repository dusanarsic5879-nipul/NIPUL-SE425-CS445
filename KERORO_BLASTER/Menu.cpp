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

		splashText->setTextAlignment(EGUIA_CENTER, EGUIA_CENTER);
		splashText->setOverrideColor(SColor(255, 255, 255, 255));
		TrackElement(splashText);
	}

	//MAIN MENU
}