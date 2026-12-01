#pragma once

#include "Handler.h"

class SaveHandler : public Handler {
public:
    explicit SaveHandler(std::shared_ptr<GameFacade> facade);
    bool handle(const std::string& cmd) override;
};
