#pragma once

#include "TerrainProxy.h"
#include "TerrainType.h"
#include <memory>
#include <string>
#include <vector>

class ILogger;

class TerrainMap {
private:
    int width_;
    int height_;
    std::vector<std::vector<std::unique_ptr<Terrain>>> cells_;
    std::shared_ptr<ILogger> logger_;

    static std::string terrainTypeName(TerrainType type);

public:
    TerrainMap(int width, int height);

    int getWidth() const;
    int getHeight() const;

    void setLogger(std::shared_ptr<ILogger> logger);

    bool resize(int width, int height);
    bool setTerrain(int x, int y, TerrainType type);
    TerrainProxy getTerrain(int x, int y) const;
    char getSymbol(int x, int y) const;
};
