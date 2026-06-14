#include "Menu.h"
#include <iostream>
#include <limits>

Menu::Menu(std::string name) : name(std::move(name)) {}

void Menu::addComponent(std::shared_ptr<IMenuComponent> component) {
    components.push_back(std::move(component));
}

void Menu::execute() {
    while (true) {
        clearScreen();
        printMenu();
        int choice = getUserChoice();

        if (choice == 0) {
            break;
        }

        if (choice > 0 && choice <= components.size()) {
            components[choice - 1]->execute();
            if (dynamic_cast<Menu*>(components[choice - 1].get()) == nullptr) {
                 std::cout << "\\nPress Enter to continue...";
                 std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\\n');
                 std::cin.get();
            }
        } else {
            std::cout << "Invalid choice. Please try again.\\n";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\\n');
            std::cin.get();
        }
    }
}

std::string Menu::getName() const {
    return name;
}

void Menu::printMenu() const {
    std::cout << "--- " << name << " ---" << std::endl;
    for (size_t i = 0; i < components.size(); ++i) {
        std::cout << i + 1 << ") " << components[i]->getName() << std::endl;
    }
    std::cout << "0) Exit" << std::endl;
    std::cout << "---------------------" << std::endl;
    std::cout << "Enter your choice: ";
}

int Menu::getUserChoice() const {
    int choice;
    safeInput(choice);
    return choice;
}

void Menu::clearScreen() const {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void Menu::safeInput(int& choice) const {
    while (!(std::cin >> choice)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\\n');
    }
}
