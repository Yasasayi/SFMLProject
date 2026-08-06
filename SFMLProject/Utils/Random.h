#pragma once

#include <random>

class Random
{
public:
	static int Range(int min, int max)
	{
		static std::random_device rd;
		static std::mt19937 gen(rd()); // mersenne twister

		std::uniform_int_distribution<int> dis(min, max);
		return dis(gen);
	}

	static bool Chance(int percentage)
	{
		return Range(1, 100) <= percentage;
	}
};