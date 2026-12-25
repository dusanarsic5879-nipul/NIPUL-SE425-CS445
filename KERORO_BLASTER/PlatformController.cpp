#include "PlatformController.h"

//Constructor 
PlatformController::PlatformController(ISceneManager* sceneManager) 
{
	smgr = sceneManager;
}

//Register a disappearing platform 
void PlatformController::AddDisappearingPlatform(const c8* platformName, f32 disappearInterval, f32 hiddenDuration) 
{
	ISceneNode* node = smgr->getSceneNodeFromName(platformName);

	if (!node) 
	{
		return;
	}

	DisappearingPlatform platform;

	platform.node = node;
	platform.disappearInteraval = disappearInterval;
	platform.hiddenDuration = hiddenDuration;

	//start the countdown until the first disappearance 
	platform.timer = disappearInterval;

	platform.visible = true;
	disappearingPlatforms.push_back(platform);
}

//Register a moving platform 
void PlatformController::AddMovingPlatform(const c8* platformName, const c8* startMarkerName, const c8* endMarkerName, f32 speed) 
{
    //Find the actual platform and its pointers
	ISceneNode* platformNode = smgr->getSceneNodeFromName(platformName);
	ISceneNode* startMarker = smgr->getSceneNodeFromName(startMarkerName);
	ISceneNode* endMarker = smgr->getSceneNodeFromName(endMarkerName);

	//Do not register the platform if they are gone 
	if (!platformName || !startMarker || !endMarker) 
	{
		return;
	}

	MovingPlatform platform;

	platform.node = platformNode;

	//save the positions of the pointers
	platform.startPosition = startMarker->getPosition();
	platform.endPosition = endMarker->getPosition();

	platform.speed = speed;

	//Start from start to end 
	platform.movingToEnd = true;

	//Place the platform at its starting point 
	platform.node->setPosition(platform.startPosition);
	
	movingPlatforms.push_back(platform);

	startMarker->setVisible(false);
	endMarker->setVisible(false);
}

//Update 
void PlatformController::Update(f32 deltaTime) 
{
    //Update disappearing platforms 
	for (auto& platform : disappearingPlatforms) 
	{
		platform.timer -= deltaTime;

		if (platform.timer <= 0.0f) 
		{
			if (platform.visible) 
			{
				//disappear 
				platform.node->setVisible(false);
				platform.visible = false;
				//wait before making it visible 
				platform.timer = platform.hiddenDuration;
			}
			else 
			{
				//appear 
				platform.node->setVisible(true);
				platform.visible = true;

				//Restart the coutdown
				platform.timer = platform.disappearInteraval;
			}
		}
	}

	//Update moving platforms
	for (auto& platform : movingPlatforms) 
	{
		vector3df currentPosition = platform.node->getPosition();

		//Determine which pointer is the current destination
		vector3df targetPosition;

		if (platform.movingToEnd) 
		{
			targetPosition = platform.endPosition;
		}
		else
		{
			targetPosition = platform.startPosition;
		}
		vector3df direction = targetPosition - currentPosition;
		f32 distance = direction.getLength();

		//check the platform has reached the end
		if (distance <= platform.speed * deltaTime || distance < 0.01f) 
		{
			platform.node->setPosition(targetPosition);
			//Reverse 
			platform.movingToEnd = !platform.movingToEnd;
		}
		else 
		{
			//Move towards the destination at the speed
			direction.normalize();
			currentPosition += direction * platform.speed * deltaTime;
			platform.node->setPosition(currentPosition);
		}
	}
}

//Clear registered platforms info 
void PlatformController::Clear() 
{
	disappearingPlatforms.clear();
	movingPlatforms.clear();

}