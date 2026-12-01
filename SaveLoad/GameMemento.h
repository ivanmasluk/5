#pragma once

#include "SaveData.h"
#include <string>
#include <vector>

class GameMemento {
private:
    std::vector<UnitData> unitsData_;
    BaseData baseData_;
    MapData mapData_;
    std::vector<NeutralObjectData> neutralObjectsData_;
    GameProgressData gameProgressData_;
    int version_ = 1;
    unsigned int checksum_ = 0;

public:
    GameMemento() = default;

    void setUnits(const std::vector<UnitData>& units);
    void setBase(const BaseData& base);
    void setMap(const MapData& map);
    void setNeutrals(const std::vector<NeutralObjectData>& neutrals);
    void setProgress(const GameProgressData& progress);
    void setVersion(int version);
    void setChecksum(unsigned int checksum);

    const std::vector<UnitData>& units() const;
    const BaseData& base() const;
    const MapData& map() const;
    const std::vector<NeutralObjectData>& neutrals() const;
    const GameProgressData& progress() const;
    int version() const;
    unsigned int checksum() const;
};
