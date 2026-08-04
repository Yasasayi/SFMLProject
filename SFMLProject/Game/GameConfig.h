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
	// hero animation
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
	// monster animation
	namespace MonsterAnimation
	{
		// edit later
		inline constexpr unsigned int FrameWidth = 96;
		inline constexpr unsigned int FrameHeight = 96;

		inline constexpr unsigned int IdleFrameCount = 4;
		inline constexpr unsigned int MoveFrameCount = 6;
		inline constexpr unsigned int AttackFrameCount = 5;

		inline constexpr float IdleFrameDuration = 0.2f;
		inline constexpr float MoveFrameDuration = 0.1f;
		inline constexpr float AttackFrameDuration = 0.08f;
	}
	// darkLord animation
	namespace DarkLordAnimation
	{
		// edit later
		inline constexpr unsigned int FrameWidth = 128;
		inline constexpr unsigned int FrameHeight = 128;

		inline constexpr unsigned int IdleFrameCount = 6;
		inline constexpr unsigned int MoveFrameCount = 8;
		inline constexpr unsigned int AttackFrameCount = 6;

		inline constexpr float IdleFrameDuration = 0.2f;
		inline constexpr float MoveFrameDuration = 0.1f;
		inline constexpr float AttackFrameDuration = 0.08f;
	}
}