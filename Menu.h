#ifndef UNTITLED1_MENU_H
#define UNTITLED1_MENU_H

#include "IMenuComponent.h"
#include <vector>
#include <memory>

class Menu : public IMenuComponent {
public:
    explicit Menu(std::string name);

    void addComponent(std::shared_ptr<IMenuComponent> component);
    void execute() override;
    std::string getName() const override;

private:
    void printMenu() const;
    int getUserChoice() const;
    void clearScreen() const;
    void safeInput(int& choice) const;

    std::string name;
    std::vector<std::shared_ptr<IMenuComponent>> components;
};

#endif //UNTITLED1_MENU_H
