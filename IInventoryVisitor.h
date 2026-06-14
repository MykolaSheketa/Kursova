#ifndef UNTITLED1_IINVENTORYVISITOR_H
#define UNTITLED1_IINVENTORYVISITOR_H

class Product; // Forward declaration

class IInventoryVisitor {
public:
    virtual ~IInventoryVisitor() = default;
    virtual void visit(const Product& product) = 0;
};

#endif //UNTITLED1_IINVENTORYVISITOR_H
