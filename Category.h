#ifndef UNTITLED1_CATEGORY_H
#define UNTITLED1_CATEGORY_H

#include <string>

class Category {
public:
    Category(std::string name, std::string aisleLocation);

    const std::string &getName() const;
    void setName(const std::string &name);

    const std::string &getAisleLocation() const;
    void setAisleLocation(const std::string &aisleLocation);

private:
    std::string name;
    std::string aisleLocation;
};

#endif //UNTITLED1_CATEGORY_H
