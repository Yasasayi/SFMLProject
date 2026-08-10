#pragma once

enum class UIAction
{
    None,

    // main menu
    NewGame,
    ContinueGame,
    LoadGame,
    ExitGame,

    // dungeon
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