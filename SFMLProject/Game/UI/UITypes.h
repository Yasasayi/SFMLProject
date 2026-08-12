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

    // save/load slot
    SelectSaveSlot,
    DeleteSaveSlot,
    CancelSaveSlot,

    // lobby
    OpenShop,
    SaveGame,
    StartStage,

    // shop
    BuyMonsterUnlock,
	BuyTrapUnlock,
	UpgradeMonsters,

    // loadout
	ToggleLoadoutMonster,
	ToggleLoadoutTrap,
	ConfirmLoadout,
	CancelLoadout,

    // reward
	ClaimReward,

	// return to lobby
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
    SaveLoad,
    Lobby,
    InGame,
    Shop,
	Loadout,
    Reward,
    GameOver
};

enum class PlacementCategory
{
    None,
    Monster,
    Trap
};

enum class SaveSlotMode
{
    Save,
    Load
};

struct PlacementSelection
{
    PlacementCategory category = PlacementCategory::None;
    std::string id; // The ID of the selected monster or trap
};

struct LoadoutSelection
{
    PlacementCategory category = PlacementCategory::None;

    std::string id; // The ID of the selected monster or trap
};