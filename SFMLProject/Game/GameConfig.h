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
	namespace Unit
	{
		// common config
		inline constexpr int AttackFrameCount = 3; // total frames in the attack animation

		namespace Hero
		{
			inline constexpr unsigned int FrameWidth = 96;
			inline constexpr unsigned int FrameHeight = 96;

			inline constexpr unsigned int IdleFrameCount = 5;
			inline constexpr unsigned int MoveFrameCount = 8;

			inline constexpr float IdleFrameDuration = 0.1f;
			inline constexpr float MoveFrameDuration = 0.1f;
			inline constexpr float AttackFrameDuration = 0.15f;
		}
		// monster animation
		namespace Monster
		{
			// edit later
			inline constexpr unsigned int FrameWidth = 96;
			inline constexpr unsigned int FrameHeight = 96;

			inline constexpr unsigned int IdleFrameCount = 4;
			inline constexpr unsigned int MoveFrameCount = 6;

			inline constexpr float IdleFrameDuration = 0.2f;
			inline constexpr float MoveFrameDuration = 0.1f;
			inline constexpr float AttackFrameDuration = 0.08f;
		}
		// darkLord animation
		namespace DarkLord
		{
			// edit later
			inline constexpr unsigned int FrameWidth = 128;
			inline constexpr unsigned int FrameHeight = 128;

			inline constexpr unsigned int IdleFrameCount = 6;
			inline constexpr unsigned int MoveFrameCount = 8;

			inline constexpr float IdleFrameDuration = 0.1f;
			inline constexpr float MoveFrameDuration = 0.1f;
			inline constexpr float AttackFrameDuration = 0.15f;
		}
	}
	// combat
	namespace Combat
	{
		inline constexpr float HeroAttackRange = 50.f;
		inline constexpr float DarkLordAttackRange = 60.f;

		inline constexpr int DamageFrame = 2; // third frame (index 2) of the attack animation is when damage is applied
		inline constexpr int EffectFrame = 2; // third frame (index 2) of the attack animation is when the effect is shown
	}
	// UI
	namespace UI
	{
		inline constexpr float HpBarWidth = 40.f;
		inline constexpr float HpBarHeight = 4.f;
		inline constexpr float HpBarOffsetY = 50.f;
	}	
}