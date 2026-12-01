#include "NeutralWorld.h"
#include "Trap.h"
#include "TreasureChest.h"
#include "Altar.h"
#include "EnergySource.h"
#include "../Strategies/DamageStrategy.h"
#include "../Strategies/AttackBoostStrategy.h"
#include "../Strategies/HealthRestoreStrategy.h"
#include "../Logging/ILogger.h"
#include "../Units/Unit.h"

void NeutralWorld::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
}

void NeutralWorld::clear() {
    objects_.clear();
}

void NeutralWorld::add(const std::string& type, int x, int y, bool isUsed, int charges) {
    NeutralObjectData data;
    data.type = type;
    data.x = x;
    data.y = y;
    data.isUsed = isUsed;
    data.charges = charges;
    objects_.push_back(data);
}

const std::vector<NeutralObjectData>& NeutralWorld::all() const {
    return objects_;
}

void NeutralWorld::setAll(const std::vector<NeutralObjectData>& objects) {
    objects_ = objects;
}

std::unique_ptr<NeutralObject> NeutralWorld::createObject(const NeutralObjectData& data) const {
    std::unique_ptr<NeutralObject> object;

    if (data.type == "trap") {
        object = std::make_unique<Trap>(std::make_shared<DamageStrategy>(5));
    } else if (data.type == "chest") {
        object = std::make_unique<TreasureChest>(std::make_shared<AttackBoostStrategy>(5));
    } else if (data.type == "altar") {
        object = std::make_unique<Altar>();
    } else if (data.type == "energy") {
        object = std::make_unique<EnergySource>(std::make_shared<HealthRestoreStrategy>());
    } else {
        return nullptr;
    }

    if (logger_ && object) {
        object->setLogger(logger_);
    }
    return object;
}

bool NeutralWorld::markUsed(int x, int y) {
    for (auto& obj : objects_) {
        if (obj.x == x && obj.y == y) {
            if (obj.charges > 0) {
                --obj.charges;
            }
            if (obj.charges <= 0) {
                obj.isUsed = true;
            }
            return true;
        }
    }
    return false;
}

bool NeutralWorld::interactAt(int x, int y, Unit& unit) {
    for (auto& obj : objects_) {
        if (obj.x != x || obj.y != y) {
            continue;
        }
        if (obj.isUsed || obj.charges <= 0) {
            return false;
        }

        auto live = createObject(obj);
        if (!live) {
            return false;
        }

        live->interact(unit);
        markUsed(x, y);
        return true;
    }
    return false;
}
