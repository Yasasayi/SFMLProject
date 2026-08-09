#pragma once

enum class UIAction
{
    None,

    SelectMonster,
    SelectTrap,

    Speed1,
    Speed2,
    Speed4,

    StartDay
};

enum class UIScreen
{
    InGame,
    MainMenu,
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