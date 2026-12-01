#pragma once

#include "GameMemento.h"
#include <functional>
#include <memory>
#include <string>

class GameField;
class TerrainMap;
class Base;
class ResourceSystem;
class BuildingManager;
class UnitManager;
class NeutralWorld;
class ILogger;

class GameEngine {
public:
    using CreateUnitFn = std::function<bool(const std::string& type, int x, int y)>;

private:
    std::shared_ptr<GameField> field_;
    std::shared_ptr<TerrainMap> terrainMap_;
    std::shared_ptr<Base> base_;
    std::shared_ptr<ResourceSystem> resourceSystem_;
    std::shared_ptr<BuildingManager> buildingManager_;
    std::shared_ptr<UnitManager> unitManager_;
    std::shared_ptr<NeutralWorld> neutralWorld_;
    CreateUnitFn createUnitFn_;
    std::shared_ptr<ILogger> logger_;
    int turnNumber_ = 0;
    std::vector<std::string> productionQueue_;
    std::vector<std::string> activeMissions_;

    bool applyMemento(const GameMemento& memento);
    bool validateMemento(const GameMemento& memento) const;

public:
    GameEngine(std::shared_ptr<GameField> field,
               std::shared_ptr<TerrainMap> terrainMap,
               std::shared_ptr<Base> base,
               std::shared_ptr<ResourceSystem> resourceSystem,
               std::shared_ptr<BuildingManager> buildingManager,
               std::shared_ptr<UnitManager> unitManager,
               std::shared_ptr<NeutralWorld> neutralWorld);

    void setCreateUnitFunction(CreateUnitFn fn);
    void setLogger(std::shared_ptr<ILogger> logger);
    void setTurnNumber(int turn);
    int turnNumber() const;

    void enqueueProduction(const std::string& item);
    void setMissions(const std::vector<std::string>& missions);

    GameMemento createMemento() const;
    bool restore(const GameMemento& memento);
};
