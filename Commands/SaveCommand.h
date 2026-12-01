#pragma once

#include "Command.h"
#include <memory>
#include <string>

class GameFacade;

class SaveCommand : public Command {
private:
    std::shared_ptr<GameFacade> facade_;
    std::string filename_;

public:
    SaveCommand(std::shared_ptr<GameMediator> mediator,
                std::shared_ptr<GameFacade> facade,
                const std::string& filename);
    bool execute() override;
};
