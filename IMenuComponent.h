#ifndef UNTITLED1_IMENUCOMPONENT_H
#define UNTITLED1_IMENUCOMPONENT_H

#include <string>
#include <memory>

class IMenuComponent {
public:
    virtual ~IMenuComponent() = default;
    virtual void execute() = 0;
    virtual std::string getName() const = 0;
};

#endif //UNTITLED1_IMENUCOMPONENT_H
