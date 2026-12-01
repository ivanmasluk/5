#include "SaveCommand.h"
#include "../Facade/GameFacade.h"
#include <iostream>

SaveCommand::SaveCommand(std::shared_ptr<GameMediator> mediator,
                         std::shared_ptr<GameFacade> facade,
                         const std::string& filename)
    : Command(std::move(mediator)),
      facade_(std::move(facade)),
      filename_(filename) {
}

bool SaveCommand::execute() {
    if (!facade_) {
        std::cout << "[Command] Save: facade отсутствует\n";
        return false;
    }
    std::cout << "[Command] Save " << filename_ << "\n";
    return facade_->saveGame(filename_);
}
