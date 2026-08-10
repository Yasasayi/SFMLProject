#include <fstream>
#include <stdexcept>
#include <utility>
#include "TrapDataLoader.h"

void TrapDataLoader::LoadFromFile(
    const std::string& filePath)
{
    std::ifstream file(filePath);

    if (!file.is_open())
    {
        throw std::runtime_error(
            "Could not open trap data file: "
            + filePath
        );
    }

    nlohmann::json jsonData;

    try
    {
        file >> jsonData;
    }
    catch (const nlohmann::json::parse_error& e)
    {
        throw std::runtime_error(
            "JSON parse error in trap data file: "
            + std::string(e.what())
        );
    }

    if (!jsonData.is_object())
    {
        throw std::runtime_error(
            "Invalid trap data format: "
            + filePath
        );
    }

    trapDataMap.clear();

    for (const auto& [trapId, trapJson]
        : jsonData.items())
    {
        TrapData data =
            trapJson.get<TrapData>();

        trapDataMap.emplace(
            trapId,
            std::move(data)
        );
    }
}

const TrapData& TrapDataLoader::GetTrapData(
    const std::string& trapId) const
{
    const auto it =
        trapDataMap.find(trapId);

    if (it == trapDataMap.end())
    {
        throw std::runtime_error(
            "Trap ID not found: " + trapId
        );
    }

    return it->second;
}

bool TrapDataLoader::Contains(
    const std::string& trapId) const
{
    return trapDataMap.contains(trapId);
}

std::vector<std::string> TrapDataLoader::GetAllTrapIds() const
{
    std::vector<std::string> trapIds;
    trapIds.reserve(trapDataMap.size());

    for (const auto& [trapId, _] : trapDataMap)
    {
        trapIds.push_back(trapId);
    }

    return trapIds;
}