#pragma once

#include <string>

enum class UIAction
{
    None,

    // main menu
    NewGame,
    ContinueGame,
    LoadGame,
    ExitGame,

    // lobby
	OpenShop,
	SaveGame,
    StartStage,

    // reward
	ClaimReward,

    // game over
	ReturnToLobby,

    // dungeon(in game)
    SelectMonster,
    SelectTrap,
    Speed1,
    Speed2,
    Speed4,
    StartDay
};

enum class UIScreen
{
    Intro,
    MainMenu,
    LoadSave,
    Lobby,
    InGame,
    Shop,
    Reward,
    GameOver
};

enum class PlacementCategory
{
    None,
    Monster,
    Trap
};

struct PlacementSelection
{
    PlacementCategory category = PlacementCategory::None;
    std::string id; // The ID of the selected monster or trap
};