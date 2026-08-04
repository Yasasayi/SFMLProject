#pragma once

namespace Config
{
    // window size
    inline constexpr unsigned int WindowWidth = 1280;
    inline constexpr unsigned int WindowHeight = 720;
    // dungeon size
    inline constexpr int DungeonRows = 3;
    inline constexpr int DungeonColumns = 5;
    // tile size
    inline constexpr float TileSize = 100.f;
	inline constexpr float TileGap = 10.f;
	// grid start position
	inline constexpr float GridStartX = 200.f;
	inline constexpr float GridStartY = 200.f;
	// animation texture frame size
	namespace HeroAnimation
    {
        inline constexpr unsigned int FrameWidth = 96;
        inline constexpr unsigned int FrameHeight = 96;

		inline constexpr unsigned int IdleFrameCount = 5;
		inline constexpr unsigned int MoveFrameCount = 8;
		inline constexpr unsigned int AttackFrameCount = 4;

		inline constexpr float IdleFrameDuration = 0.2f;
		inline constexpr float MoveFrameDuration = 0.1f;
		inline constexpr float AttackFrameDuration = 0.08f;
	}
}