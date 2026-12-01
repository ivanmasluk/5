#pragma once

#include <map>
#include <string>
#include <vector>

struct UnitData {
    int id = 0;
    std::string type;
    int health = 0;
    int maxHealth = 0;
    int attack = 0;
    int armor = 0;
    int x = 0;
    int y = 0;
    int baseSpeed = 1;
    double moveProgress = 0.0;
    int terrainDefenseBonus = 0;
};

struct BuildingData {
    int id = 0;
    std::string type;
    int health = 0;
    int x = 0;
    int y = 0;
    int buildProgress = 100;
    bool completed = true;
};

struct BaseData {
    int x = 0;
    int y = 0;
    int health = 0;
    int defenseLevel = 0;
    int maxUnits = 0;
    int livingUnits = 0;
    int resources = 0;
    int wood = 0;
    int metal = 0;
    int energy = 0;
    std::map<std::string, int> allocated;
    std::vector<BuildingData> buildings;
};

struct MapData {
    int width = 0;
    int height = 0;
    std::vector<int> terrainTypes;
};

struct NeutralObjectData {
    std::string type;
    int x = 0;
    int y = 0;
    bool isUsed = false;
    int charges = 0;
};

struct GameProgressData {
    std::string currentResearch;
    int researchTurnsLeft = 0;
    int turnNumber = 0;
    std::vector<std::string> productionQueue;
    std::vector<std::string> activeMissions;
};
