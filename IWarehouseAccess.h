#ifndef UNTITLED1_IWAREHOUSEACCESS_H
#define UNTITLED1_IWAREHOUSEACCESS_H

#include <string>

class IWarehouseAccess {
public:
    virtual ~IWarehouseAccess() = default;
    virtual bool secureAddProduct(const std::string& sku, const std::string& name, int quantity, double price, const std::string& categoryName) = 0;
    virtual bool secureRemoveProduct(const std::string& sku) = 0;
};

#endif //UNTITLED1_IWAREHOUSEACCESS_H
