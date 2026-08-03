#pragma once

namespace Config
{
    inline constexpr unsigned int WindowWidth = 1280;
    inline constexpr unsigned int WindowHeight = 720;

    inline constexpr int DungeonRows = 3;
    inline constexpr int DungeonColumns = 5;

    inline constexpr float TileSize = 120.f;
	inline constexpr float TileGap = 10.f;

	inline constexpr float GridStartX = (WindowWidth - (DungeonColumns * TileSize)) / 2.f;
	inline constexpr float GridStartY = (WindowHeight - (DungeonRows * TileSize)) / 2.f;
}