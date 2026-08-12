#pragma once

#include <string>
#include <optional>
#include "Game/Save/SaveData.h"

class SaveManager
{
private:
	std::string saveDirectory = "Data/save";

	std::string GetSavePath(int slot) const;
public:
	bool Save(int slot, const SaveData& saveData) const;
	bool Load(int slot, SaveData& saveData) const;

	bool Exists(int slot) const;
	
	bool Delete(int slot) const;

	std::vector<int> GetExistingSlots() const;
	std::optional<int> GetLatestSlot() const;
};

