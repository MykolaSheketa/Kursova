#ifndef UNTITLED1_CONSOLEUTILS_H
#define UNTITLED1_CONSOLEUTILS_H

#include <string>

namespace ConsoleUtils {
    std::string readString(const std::string& prompt);
    int readInt(const std::string& prompt);
    double readDouble(const std::string& prompt);
}

#endif //UNTITLED1_CONSOLEUTILS_H
