#include "GameManager.h"

GameManager::GameManager()
{
	currentState = SPLASH_SCREEN;
	currentMission = MISSION_NETURAL;
	currentStage = 1;
	lives = 3;
	objectiveText = L"Reach the Pekopon Tower";
	objectiveProgress = 0;
	objectiveTarget = 0;

	stageTimer = 0.0f;
	timerEnabled = false;
}

//GAME STATE
GameState GameManager::GetGameState() const 
{
	return currentState;
}

void GameManager::SetGameState(GameState state) 
{
	currentState = state;
}

//MISSIONS LOGIC
MissionType GameManager::GetMission() const 
{
	return currentMission;
}

void GameManager::SetMission(MissionType mission) 
{
	currentMission = mission;

	//This is only for stage1 
	//the other 3 stages set their own objectives in their scripts 
	if (currentStage == 1) 
	{
		switch (currentMission) 
		{
		case MISSION_DARK:
			SetObjective(L"DEFEAT 10 PEKOPONS", 10);
			break;
		case MISSION_HERO:
			SetObjective(L"Find Chiyo's 5 friends", 5);
			break;
		case MISSION_NETURAL:
			SetObjective(L"Reach Pekopon Tower", 0);
			break;
		}
	}
}

//OBJECTIVES LOGIC
void GameManager::SetObjective(const wchar_t* text, int target) 
{
	objectiveText = text;
	objectiveTarget = target;
	objectiveProgress = 0;
}

const wchar_t* GameManager::GetObjectiveText() const 
{
	return objectiveText;
}

int GameManager::GetObjectiveProgress() const
{
	return objectiveProgress;
}

int GameManager::GetObjectiveTarget() const 
{
	return objectiveTarget;
}

void GameManager::SetObjectiveProgress(int progress) 
{
	objectiveProgress = progress;

	if (objectiveProgress < 0) 
	{
		objectiveProgress = 0;
	}

	if (objectiveTarget > 0 && objectiveProgress > objectiveTarget) 
	{
		objectiveProgress = objectiveTarget;
	}
}

void GameManager::AddObjectiveProgress(int amount)
{
	SetObjectiveProgress(objectiveProgress + amount);
}

//START GAME LOGIC 
void GameManager::StartNewGame() 
{
	lives = 3;
	currentStage = 1;

	currentMission = MISSION_NETURAL;
	SetObjective(L"Reach the Pekopon Tower", 0);

	stageTimer = 0.0f;
	timerEnabled = false;

	//main.cpp loads the stage
	currentState = LOADING_STAGE;
}

//LOADING 
void GameManager::StageLoaded(bool success)
{
	if (success) 
	{
		currentState = PLAYING;
	}
	else 
	{
		currentState = GAME_OVER;
	}
}

//COMPLETE STAGE LOGIC
void GameManager::CompleteStage() 
{
	//stage 1 determines which second stage loads 

	if (currentStage == 1) 
	{
		switch (currentMission)
		{
		case MISSION_HERO:
			currentStage = 2;
			break;
		case MISSION_NETURAL:
			currentStage = 3;
			break;
		case MISSION_DARK:
			currentStage = 4;
			break;
		}
		currentState = STAGE_BRIEING;
	}
	else 
	{
		//YOU BEAT THE ROUTE
		currentState = GAME_COMPLETE;
	}
}

int GameManager::GetCurrentStage()const 
{
	return currentStage;
}

//STAGE FILEPATH
const char* GameManager::GetStagePath()const 
{
	switch (currentStage) 
	{
	case 1:
		return "Resources/stage_1.irr";
	case 2:
		return "Resources/stage_2A.irr";
	case 3:
		return "Resources/stage2B.irr";
		
	case 4:
		return "Resources/stage2C.irr";

	default:
		return "";

	}
}

//timer update 
void GameManager::Update(f32 deltaTime) 
{
	if (currentState != PLAYING) 
	{
		return;
	}

	if (timerEnabled) 
	{
		stageTimer -= deltaTime;

		if (stageTimer <= 0.0f) 
		{
			stageTimer = 0.0f;
			LoseLife();
		}
	}
}

//timer 
void GameManager::SetStageTimer(f32 seconds) 
{
	stageTimer = seconds;
	if (stageTimer < 0.0f)
	{
		stageTimer = 0.0f;
	}
	timerEnabled = true;
}
void GameManager::DisableStageTimer() 
{
	timerEnabled = false;
	stageTimer = 0.0f;
}

f32 GameManager::GetRemainingTime() const
{
	return stageTimer;
}

//lives 
void GameManager::LoseLife() 
{
	if (lives > 0) 
	{
		lives--;
	}
	if (lives <= 0) 
	{
		lives = 0;
		currentState = GAME_OVER;
	}
}

void GameManager::AddLife() 
{
	lives++;
}

int GameManager::GetLives() const 
{
	return lives;
}

//Pause 
void GameManager::PauseGame()
{
	if (currentState == PLAYING) 
	{
		currentState = PAUSED;
	}
}

void GameManager::ResumeGame()
{
	if (currentState == PAUSED) 
	{
		currentState = PLAYING;
	}
}

void GameManager::ReturnToMenu() 
{
	currentState = MAIN_MENU;
	currentStage = 1;
	currentMission = MISSION_NETURAL;
	lives = 3;
	SetObjective(L"Reach the Pekopon tower", 0);
	DisableStageTimer();
}