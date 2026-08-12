#include <fstream>
#include <filesystem>

#include "SaveManager.h"

std::string SaveManager::GetSavePath(int slot) const
{
    return saveDirectory + "/save_" + std::to_string(slot) + ".json";
}

bool SaveManager::Save(int slot, const SaveData& data) const
{
    if (slot < 0)
    {
        return false;
    }

    std::filesystem::create_directories(saveDirectory);

    std::ofstream file(GetSavePath(slot));

    if (!file.is_open())
    {
        return false;
    }

    try
    {
        const nlohmann::json json = data;

        file << json.dump(4);

        return true;
    }
    catch (const std::exception&)
    {
        return false;
    }
}

bool SaveManager::Load(int slot, SaveData& data) const
{
    if (slot < 0)
    {
        return false;
    }

    std::ifstream file(GetSavePath(slot));

    if (!file.is_open())
    {
        return false;
    }

    try
    {
        nlohmann::json json;

        file >> json;

        data = json.get<SaveData>();

        return true;
    }
    catch (const std::exception&)
    {
        return false;
    }
}

bool SaveManager::Exists(int slot) const
{
    return std::filesystem::exists(GetSavePath(slot));
}

bool SaveManager::Delete(int slot) const
{
    const std::string path = GetSavePath(slot);

    if (!std::filesystem::exists(path))
    {
        return false;
    }

    return std::filesystem::remove(path);
}

std::vector<int> SaveManager::GetExistingSlots() const
{
    std::vector<int> slots;

    for (int slot = 0; slot < 3; ++slot)
    {
        if (Exists(slot))
        {
            slots.push_back(slot);
        }
    }

    return slots;
}

std::optional<int> SaveManager::GetLatestSlot() const
{
    std::optional<int> latestSlot;

    std::filesystem::file_time_type latestTime;

    for (int slot = 0; slot < 3; ++slot)
    {
        const std::string path = GetSavePath(slot);

        if (!std::filesystem::exists(path))
        {
            continue;
        }

        const auto writeTime = std::filesystem::last_write_time(path);

        if (!latestSlot.has_value() || writeTime > latestTime)
        {
            latestSlot = slot;
            latestTime = writeTime;
        }
    }

    return latestSlot;
}