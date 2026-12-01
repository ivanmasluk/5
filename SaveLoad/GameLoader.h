#pragma once

#include "GameMemento.h"
#include <string>

class GameLoader {
public:
    static bool load(const std::string& filename, GameMemento& outMemento);
};
