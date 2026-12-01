#pragma once

#include "../Buildings/Building.h"
#include <memory>
#include <string>
#include <vector>

class BuildingManager {
private:
    std::vector<std::shared_ptr<Building>> buildings_;
    int nextId_ = 1;
    std::string activeResearch_;
    int researchTurnsLeft_ = 0;

public:
    bool buildBuilding(const std::string& type, int x, int y);
    bool startResearch(const std::string& technologyId);
    bool produceUnit(const std::string& unitType, int buildingId);
    Building* getBuildingById(int id);
    const std::vector<std::shared_ptr<Building>>& getBuildings() const;
    void tickResearch();
    void clear();
    bool restoreBuilding(int id, const std::string& type, int health, int x, int y,
                         int buildProgress, bool completed);
    void setResearchState(const std::string& tech, int turnsLeft);
    void setNextId(int id);
    const std::string& getActiveResearch() const;
    int getResearchTurnsLeft() const;
    void print() const;
};
