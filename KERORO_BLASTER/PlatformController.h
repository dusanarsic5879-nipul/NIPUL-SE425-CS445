#pragma once

#include <irrlicht.h>
#include <vector>


using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace std;

class PlatformController 
{
private:
	//Information about a disappearing platform 
	struct DisappearingPlatform 
	{
		ISceneNode* node;

		f32 disappearInteraval;
		f32 hiddenDuration;
		f32 timer;

		bool visible;
	};

	//Information about a platform that moves between two markers
	struct MovingPlatform 
	{
		ISceneNode* node;

		vector3df startPosition;
		vector3df endPosition;

		f32 speed;
		bool movingToEnd;
	};

	ISceneManager* smgr;

	vector<DisappearingPlatform> disappearingPlatforms;
	vector<MovingPlatform> movingPlatforms;

public:
	PlatformController(ISceneManager* sceneManager);
	//Add dissapearing 
	void AddDisappearingPlatform(const c8* platformName, f32 disappearInterval, f32 hiddenDuration);
	//add moving
	void AddMovingPlatform(const c8* platformName, const c8* startMarkerName, const c8* endMarkerName, f32 speed);
	//update 
	void Update(f32 deltaTime);
	//clears the platforms
	void Clear();
};