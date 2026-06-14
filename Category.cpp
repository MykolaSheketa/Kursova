#include "Category.h"

Category::Category(std::string name, std::string aisleLocation)
    : name(std::move(name)), aisleLocation(std::move(aisleLocation)) {}

const std::string &Category::getName() const {
    return name;
}

void Category::setName(const std::string &name) {
    Category::name = name;
}

const std::string &Category::getAisleLocation() const {
    return aisleLocation;
}

void Category::setAisleLocation(const std::string &aisleLocation) {
    Category::aisleLocation = aisleLocation;
}
