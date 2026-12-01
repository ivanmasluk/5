#include "GameEngine.h"
#include "../GameField.h"
#include "../Terrain/TerrainMap.h"
#include "../Terrain/TerrainType.h"
#include "../Base/Base.h"
#include "../Systems/ResourceSystem.h"
#include "../Systems/BuildingManager.h"
#include "../Systems/UnitManager.h"
#include "../NeutralObjects/NeutralWorld.h"
#include "../Units/Unit.h"
#include "../Logging/ILogger.h"
#include <iostream>
#include <set>

GameEngine::GameEngine(std::shared_ptr<GameField> field,
                       std::shared_ptr<TerrainMap> terrainMap,
                       std::shared_ptr<Base> base,
                       std::shared_ptr<ResourceSystem> resourceSystem,
                       std::shared_ptr<BuildingManager> buildingManager,
                       std::shared_ptr<UnitManager> unitManager,
                       std::shared_ptr<NeutralWorld> neutralWorld)
    : field_(std::move(field)),
      terrainMap_(std::move(terrainMap)),
      base_(std::move(base)),
      resourceSystem_(std::move(resourceSystem)),
      buildingManager_(std::move(buildingManager)),
      unitManager_(std::move(unitManager)),
      neutralWorld_(std::move(neutralWorld)) {
}

void GameEngine::setCreateUnitFunction(CreateUnitFn fn) {
    createUnitFn_ = std::move(fn);
}

void GameEngine::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
}

void GameEngine::setTurnNumber(int turn) {
    turnNumber_ = turn;
}

int GameEngine::turnNumber() const {
    return turnNumber_;
}

void GameEngine::enqueueProduction(const std::string& item) {
    productionQueue_.push_back(item);
}

void GameEngine::setMissions(const std::vector<std::string>& missions) {
    activeMissions_ = missions;
}

static TerrainType intToTerrain(int value) {
    if (value == 1) {
        return TerrainType::Forest;
    }
    if (value == 2) {
        return TerrainType::Swamp;
    }
    if (value == 3) {
        return TerrainType::Mountains;
    }
    return TerrainType::Plains;
}

static bool isKnownUnitType(const std::string& type) {
    return type == "Swordsman" || type == "Spearman" ||
           type == "LightArcher" || type == "HeavyArcher" ||
           type == "Cataphract" || type == "HorseArcher" ||
           type == "infantry" || type == "spearman" ||
           type == "archer" || type == "heavy_archer" ||
           type == "cavalry" || type == "cataphract";
}

static bool isKnownBuildingType(const std::string& type) {
    return type == "barracks" || type == "hospital" ||
           type == "laboratory" || type == "warehouse";
}

bool GameEngine::validateMemento(const GameMemento& memento) const {
    const MapData& mapData = memento.map();
    if (mapData.width <= 0 || mapData.height <= 0) {
        std::cerr << "[GameEngine] Некорректный размер карты\n";
        return false;
    }
    if (mapData.width > 256 || mapData.height > 256) {
        std::cerr << "[GameEngine] Слишком большая карта\n";
        return false;
    }
    if (static_cast<int>(mapData.terrainTypes.size()) != mapData.width * mapData.height) {
        std::cerr << "[GameEngine] Неверное число клеток ландшафта\n";
        return false;
    }

    std::set<std::pair<int, int>> occupied;
    for (const auto& u : memento.units()) {
        if (!isKnownUnitType(u.type)) {
            std::cerr << "[GameEngine] Неизвестный тип юнита: " << u.type << "\n";
            return false;
        }
        if (u.id <= 0 || u.health < 0 || u.attack < 0 || u.armor < 0) {
            std::cerr << "[GameEngine] Некорректные характеристики юнита id=" << u.id << "\n";
            return false;
        }
        if (u.x < 0 || u.y < 0 || u.x >= mapData.width || u.y >= mapData.height) {
            std::cerr << "[GameEngine] Юнит вне карты\n";
            return false;
        }
        if (!occupied.insert({u.x, u.y}).second) {
            std::cerr << "[GameEngine] Два юнита на одной клетке\n";
            return false;
        }
    }

    for (const auto& b : memento.base().buildings) {
        if (!isKnownBuildingType(b.type)) {
            std::cerr << "[GameEngine] Неизвестный тип здания: " << b.type << "\n";
            return false;
        }
        if (b.id <= 0) {
            std::cerr << "[GameEngine] Некорректный id здания\n";
            return false;
        }
    }

    for (const auto& n : memento.neutrals()) {
        if (n.x < 0 || n.y < 0 || n.x >= mapData.width || n.y >= mapData.height) {
            std::cerr << "[GameEngine] Нейтрал вне карты\n";
            return false;
        }
    }

    return true;
}

GameMemento GameEngine::createMemento() const {
    GameMemento memento;
    memento.setVersion(1);

    std::vector<UnitData> units;
    for (auto& unit : *field_) {
        UnitData data;
        data.id = unit.getId();
        data.type = unit.getType();
        data.health = unit.getHealth().getValue();
        data.maxHealth = unit.getMaxHealth();
        data.attack = unit.getAttack().getValue();
        data.armor = unit.getArmor().getValue();
        data.x = unit.getX();
        data.y = unit.getY();
        data.baseSpeed = unit.getBaseSpeed();
        data.moveProgress = unit.getMoveProgress();
        data.terrainDefenseBonus = unit.getTerrainDefenseBonus();
        units.push_back(data);
    }
    memento.setUnits(units);

    BaseData baseData;
    baseData.x = base_->getX();
    baseData.y = base_->getY();
    baseData.health = base_->getHealth();
    baseData.defenseLevel = base_->getDefenseLevel();
    baseData.maxUnits = static_cast<int>(base_->getMaxUnits());
    baseData.livingUnits = static_cast<int>(base_->getLivingUnits());
    baseData.resources = base_->getResources();
    baseData.wood = resourceSystem_->getWood();
    baseData.metal = resourceSystem_->getMetal();
    baseData.energy = resourceSystem_->getEnergy();
    baseData.allocated = resourceSystem_->getAllocatedMap();

    for (const auto& building : buildingManager_->getBuildings()) {
        BuildingData bd;
        bd.id = building->getId();
        bd.type = building->getType();
        bd.health = building->getHealth();
        bd.x = building->getX();
        bd.y = building->getY();
        bd.buildProgress = building->getBuildProgress();
        bd.completed = building->isCompleted();
        baseData.buildings.push_back(bd);
    }
    memento.setBase(baseData);

    MapData mapData;
    mapData.width = terrainMap_->getWidth();
    mapData.height = terrainMap_->getHeight();
    mapData.terrainTypes.reserve(mapData.width * mapData.height);
    for (int y = 0; y < mapData.height; ++y) {
        for (int x = 0; x < mapData.width; ++x) {
            char symbol = terrainMap_->getSymbol(x, y);
            int code = 0;
            if (symbol == '*') {
                code = 1;
            } else if (symbol == '~') {
                code = 2;
            } else if (symbol == '^') {
                code = 3;
            }
            mapData.terrainTypes.push_back(code);
        }
    }
    memento.setMap(mapData);

    if (neutralWorld_) {
        memento.setNeutrals(neutralWorld_->all());
    } else {
        memento.setNeutrals({});
    }

    GameProgressData progress;
    progress.currentResearch = buildingManager_->getActiveResearch();
    progress.researchTurnsLeft = buildingManager_->getResearchTurnsLeft();
    progress.turnNumber = turnNumber_;
    progress.productionQueue = productionQueue_;
    progress.activeMissions = activeMissions_;
    memento.setProgress(progress);

    return memento;
}

bool GameEngine::applyMemento(const GameMemento& memento) {
    if (!createUnitFn_) {
        std::cerr << "[GameEngine] Нет функции создания юнитов\n";
        return false;
    }

    const MapData& mapData = memento.map();

    field_->clear();
    base_->clearTrackedUnits();
    buildingManager_->clear();
    terrainMap_->setLogger(nullptr);
    if (neutralWorld_) {
        neutralWorld_->clear();
    }

    if (!field_->resize(mapData.width, mapData.height, field_->getMaxUnits())) {
        std::cerr << "[GameEngine] Не удалось изменить размер поля\n";
        return false;
    }
    if (!terrainMap_->resize(mapData.width, mapData.height)) {
        std::cerr << "[GameEngine] Не удалось изменить размер карты ландшафта\n";
        return false;
    }

    for (int y = 0; y < mapData.height; ++y) {
        for (int x = 0; x < mapData.width; ++x) {
            const int index = y * mapData.width + x;
            int code = 0;
            if (index < static_cast<int>(mapData.terrainTypes.size())) {
                code = mapData.terrainTypes[index];
            }
            terrainMap_->setTerrain(x, y, intToTerrain(code));
        }
    }

    const BaseData& baseData = memento.base();
    resourceSystem_->setAll(baseData.wood, baseData.metal, baseData.energy);
    resourceSystem_->setAllocated(baseData.allocated);
    base_->restoreState(baseData.health, baseData.defenseLevel,
                        static_cast<size_t>(baseData.maxUnits),
                        0, baseData.resources);

    for (const auto& bd : baseData.buildings) {
        if (!buildingManager_->restoreBuilding(bd.id, bd.type, bd.health, bd.x, bd.y,
                                              bd.buildProgress, bd.completed)) {
            std::cerr << "[GameEngine] Не удалось восстановить здание " << bd.type << "\n";
            return false;
        }
    }

    const GameProgressData& progress = memento.progress();
    buildingManager_->setResearchState(progress.currentResearch, progress.researchTurnsLeft);
    turnNumber_ = progress.turnNumber;
    productionQueue_ = progress.productionQueue;
    activeMissions_ = progress.activeMissions;

    int maxId = 0;
    for (const auto& ud : memento.units()) {
        if (!createUnitFn_(ud.type, ud.x, ud.y)) {
            std::cerr << "[GameEngine] Не удалось восстановить юнита " << ud.type << "\n";
            return false;
        }

        Unit* unit = field_->getUnit(ud.x, ud.y);
        if (unit == nullptr) {
            std::cerr << "[GameEngine] Юнит не найден на поле после создания\n";
            return false;
        }

        unit->setId(ud.id);
        unit->setHealthValue(ud.health);
        unit->setArmorValue(ud.armor);
        unit->setAttackValue(ud.attack);
        unit->setMaxHealth(ud.maxHealth > 0 ? ud.maxHealth : ud.health);
        unit->setBaseSpeed(ud.baseSpeed);
        unit->resetMoveProgress();
        unit->addMoveProgress(ud.moveProgress);
        unit->setTerrainDefenseBonus(ud.terrainDefenseBonus);
        unit->clearObservers();
        unit->subscribe(base_.get());

        if (ud.id > maxId) {
            maxId = ud.id;
        }
    }

    base_->clearTrackedUnits();
    size_t living = 0;
    for (auto& unit : *field_) {
        base_->trackUnitId(unit.getId());
        ++living;
    }
    base_->restoreState(baseData.health, baseData.defenseLevel,
                        static_cast<size_t>(baseData.maxUnits),
                        living, baseData.resources);

    if (neutralWorld_) {
        neutralWorld_->setAll(memento.neutrals());
        if (logger_) {
            neutralWorld_->setLogger(logger_);
        }
    }

    Unit::setNextId(maxId + 1);
    if (logger_) {
        terrainMap_->setLogger(logger_);
    }
    return true;
}

bool GameEngine::restore(const GameMemento& memento) {
    if (!validateMemento(memento)) {
        return false;
    }

    const GameMemento backup = createMemento();
    const std::shared_ptr<ILogger> terrainLogger = logger_;

    if (!applyMemento(memento)) {
        std::cerr << "[GameEngine] Восстановление не удалось, откат к прежнему состоянию\n";
        if (!applyMemento(backup)) {
            std::cerr << "[GameEngine] Критическая ошибка: откат тоже не удался\n";
        }
        if (terrainLogger) {
            terrainMap_->setLogger(terrainLogger);
        }
        return false;
    }

    return true;
}
