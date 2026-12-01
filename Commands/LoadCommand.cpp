#include "LoadCommand.h"
#include "../Facade/GameFacade.h"
#include <iostream>

LoadCommand::LoadCommand(std::shared_ptr<GameMediator> mediator,
                         std::shared_ptr<GameFacade> facade,
                         const std::string& filename)
    : Command(std::move(mediator)),
      facade_(std::move(facade)),
      filename_(filename) {
}

bool LoadCommand::execute() {
    if (!facade_) {
        std::cout << "[Command] Load: facade отсутствует\n";
        return false;
    }
    std::cout << "[Command] Load " << filename_ << "\n";
    return facade_->loadGame(filename_);
}
