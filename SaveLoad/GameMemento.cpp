#include "GameMemento.h"

void GameMemento::setUnits(const std::vector<UnitData>& units) {
    unitsData_ = units;
}

void GameMemento::setBase(const BaseData& base) {
    baseData_ = base;
}

void GameMemento::setMap(const MapData& map) {
    mapData_ = map;
}

void GameMemento::setNeutrals(const std::vector<NeutralObjectData>& neutrals) {
    neutralObjectsData_ = neutrals;
}

void GameMemento::setProgress(const GameProgressData& progress) {
    gameProgressData_ = progress;
}

void GameMemento::setVersion(int version) {
    version_ = version;
}

void GameMemento::setChecksum(unsigned int checksum) {
    checksum_ = checksum;
}

const std::vector<UnitData>& GameMemento::units() const {
    return unitsData_;
}

const BaseData& GameMemento::base() const {
    return baseData_;
}

const MapData& GameMemento::map() const {
    return mapData_;
}

const std::vector<NeutralObjectData>& GameMemento::neutrals() const {
    return neutralObjectsData_;
}

const GameProgressData& GameMemento::progress() const {
    return gameProgressData_;
}

int GameMemento::version() const {
    return version_;
}

unsigned int GameMemento::checksum() const {
    return checksum_;
}
