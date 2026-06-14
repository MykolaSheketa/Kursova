#ifndef UNTITLED1_MENUACTION_H
#define UNTITLED1_MENUACTION_H

#include "IMenuComponent.h"
#include <functional>

class MenuAction : public IMenuComponent {
public:
    MenuAction(std::string name, std::function<void()> action);

    void execute() override;
    std::string getName() const override;

private:
    std::string name;
    std::function<void()> action;
};

#endif //UNTITLED1_MENUACTION_H
