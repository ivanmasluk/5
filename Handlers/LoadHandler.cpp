#include "LoadHandler.h"
#include "../Facade/GameFacade.h"
#include "../Commands/LoadCommand.h"
#include <sstream>

LoadHandler::LoadHandler(std::shared_ptr<GameFacade> facade)
    : Handler(std::move(facade)) {
}

bool LoadHandler::handle(const std::string& cmd) {
    std::istringstream in(cmd);
    std::string a;
    std::string filename;
    if (!(in >> a >> filename)) {
        return passToNext(cmd);
    }
    if (a != "load") {
        return passToNext(cmd);
    }

    auto command = std::make_shared<LoadCommand>(
        facade_->getMediator(), facade_, filename
    );
    return facade_->executeCommand(command);
}
