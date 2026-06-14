#include "ConsoleUtils.h"
#include <iostream>
#include <limits>

namespace ConsoleUtils {

    void clearInputBuffer() {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\\n');
    }

    std::string readString(const std::string& prompt) {
        std::cout << prompt;
        std::string value;
        std::getline(std::cin, value);
        if (value.empty()) {
            std::getline(std::cin, value);
        }
        return value;
    }

    int readInt(const std::string& prompt) {
        int value;
        while (true) {
            std::cout << prompt;
            std::cin >> value;
            if (std::cin.good() && value >= 0) {
                clearInputBuffer();
                return value;
            }
            std::cout << "Invalid input. Please enter a positive number." << std::endl;
            std::cin.clear();
            clearInputBuffer();
        }
    }

    double readDouble(const std::string& prompt) {
        double value;
        while (true) {
            std::cout << prompt;
            std::cin >> value;
            if (std::cin.good() && value >= 0.0) {
                clearInputBuffer();
                return value;
            }
            std::cout << "Invalid input. Please enter a positive decimal value." << std::endl;
            std::cin.clear();
            clearInputBuffer();
        }
    }
}
