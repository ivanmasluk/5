#pragma once

#include "../SaveLoad/SaveData.h"
#include "NeutralObject.h"
#include <memory>
#include <string>
#include <vector>

class Unit;
class ILogger;

class NeutralWorld {
private:
    std::vector<NeutralObjectData> objects_;
    std::shared_ptr<ILogger> logger_;

public:
    void setLogger(std::shared_ptr<ILogger> logger);
    void clear();
    void add(const std::string& type, int x, int y, bool isUsed = false, int charges = 1);
    const std::vector<NeutralObjectData>& all() const;
    void setAll(const std::vector<NeutralObjectData>& objects);

    bool interactAt(int x, int y, Unit& unit);
    bool markUsed(int x, int y);

    std::unique_ptr<NeutralObject> createObject(const NeutralObjectData& data) const;
};
