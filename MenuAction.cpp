#include "MenuAction.h"
#include <utility>

MenuAction::MenuAction(std::string name, std::function<void()> action)
    : name(std::move(name)), action(std::move(action)) {}

void MenuAction::execute() {
    if (action) {
        action();
    }
}

std::string MenuAction::getName() const {
    return name;
}
