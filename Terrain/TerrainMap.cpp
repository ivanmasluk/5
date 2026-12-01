#include "TerrainMap.h"

#include "Plains.h"
#include "Forest.h"
#include "Swamp.h"
#include "Mountains.h"
#include "../Logging/ILogger.h"
#include "../Logging/LogEvent.h"
#include <sstream>
#include <stdexcept>

TerrainMap::TerrainMap(int width, int height)
    : width_(width),
      height_(height) {
    if (width_ <= 0) {
        width_ = 1;
    }
    if (height_ <= 0) {
        height_ = 1;
    }

    cells_.resize(height_);
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            cells_[y].push_back(std::make_unique<Plains>());
        }
    }
}

int TerrainMap::getWidth() const {
    return width_;
}

int TerrainMap::getHeight() const {
    return height_;
}

void TerrainMap::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
}

std::string TerrainMap::terrainTypeName(TerrainType type) {
    if (type == TerrainType::Plains) {
        return "plains";
    }
    if (type == TerrainType::Forest) {
        return "forest";
    }
    if (type == TerrainType::Swamp) {
        return "swamp";
    }
    if (type == TerrainType::Mountains) {
        return "mountains";
    }
    return "unknown";
}

bool TerrainMap::resize(int width, int height) {
    if (width <= 0 || height <= 0) {
        return false;
    }
    width_ = width;
    height_ = height;
    cells_.clear();
    cells_.resize(height_);
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            cells_[y].push_back(std::make_unique<Plains>());
        }
    }
    return true;
}

bool TerrainMap::setTerrain(int x, int y, TerrainType type) {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        return false;
    }

    if (type == TerrainType::Plains) {
        cells_[y][x] = std::make_unique<Plains>();
    } else if (type == TerrainType::Forest) {
        cells_[y][x] = std::make_unique<Forest>();
    } else if (type == TerrainType::Swamp) {
        cells_[y][x] = std::make_unique<Swamp>();
    } else if (type == TerrainType::Mountains) {
        cells_[y][x] = std::make_unique<Mountains>();
    } else {
        return false;
    }

    if (logger_ != nullptr) {
        std::ostringstream oss;
        oss << "Ландшафт в (" << x << "," << y << ") изменён на "
            << terrainTypeName(type);
        logger_->log(LogEvent("INFO", "ENV", oss.str()));
    }

    return true;
}

TerrainProxy TerrainMap::getTerrain(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        throw std::out_of_range("Terrain coordinates are out of range.");
    }

    return TerrainProxy(*cells_[y][x]);
}

char TerrainMap::getSymbol(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        return '?';
    }
    return cells_[y][x]->getSymbol();
}
