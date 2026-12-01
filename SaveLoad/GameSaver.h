#pragma once

#include "GameEngine.h"
#include <string>

class GameSaver {
public:
    static bool save(const GameEngine& engine, const std::string& filename);
};
