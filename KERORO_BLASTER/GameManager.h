#pragma once

#include <irrlicht.h>

using namespace irr;

//game states 
enum GameState 
{
	SPLASH_SCREEN,
	MAIN_MENU,
	STAGE_BRIEING,
	LOADING_STAGE,
	PLAYING,
	PAUSED,
	GAME_OVER,
	GAME_COMPLETE
};

//missions
enum MissionType 
{
	MISSION_DARK,
	MISSION_HERO,
	MISSION_NETURAL
};

class GameManager 
{
private:
	//current game state 
	GameState currentState;

	//selected mission
	MissionType currentMission;

	//current stage 1-city,2-Frutiger,3-Forest,4-Hotel Gingarou
	int currentStage;

    //lives 
	int lives;

	//current objective info
	const wchar_t* objectiveText;
	int objectiveProgress;
	int objectiveTarget;

	//stage timer
	f32 stageTimer;
	bool timerEnabled;

public:
	GameManager();

	//game state 
	GameState GetGameState() const;
	void SetGameState(GameState state);

	//mission 
	MissionType GetMission() const;
	void SetMission(MissionType mission);

	//objectives
	void SetObjective(const wchar_t* text, int target);
	const wchar_t* GetObjectiveText() const;
	
	int GetObjectiveProgress() const;
	int GetObjectiveTarget() const;

	void SetObjectiveProgress(int progress);
	void AddObjectiveProgress(int amount = 1);

	//logic
	void StartNewGame();
	void StageLoaded(bool success);
	void CompleteStage();

	int GetCurrentStage() const;
	const char* GetStagePath() const; //this is the way stages are layed out 

	//timer

	void Update(f32 deltaTime);
	void SetStageTimer(f32 seconds);
	void DisableStageTimer();
	f32 GetRemainingTime() const;

	//lives 
	void LoseLife();
	void AddLife();

	int GetLives() const;

	//pause/menu 
	void PauseGame();
	void ResumeGame();
	void ReturnToMenu();


};