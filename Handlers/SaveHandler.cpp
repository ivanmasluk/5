#include "SaveHandler.h"
#include "../Facade/GameFacade.h"
#include "../Commands/SaveCommand.h"
#include <sstream>

SaveHandler::SaveHandler(std::shared_ptr<GameFacade> facade)
    : Handler(std::move(facade)) {
}

bool SaveHandler::handle(const std::string& cmd) {
    std::istringstream in(cmd);
    std::string a;
    std::string filename;
    if (!(in >> a >> filename)) {
        return passToNext(cmd);
    }
    if (a != "save") {
        return passToNext(cmd);
    }

    auto command = std::make_shared<SaveCommand>(
        facade_->getMediator(), facade_, filename
    );
    return facade_->executeCommand(command);
}
