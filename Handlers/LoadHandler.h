#pragma once

#include "Handler.h"

class LoadHandler : public Handler {
public:
    explicit LoadHandler(std::shared_ptr<GameFacade> facade);
    bool handle(const std::string& cmd) override;
};
