#ifndef UNTITLED1_WAREHOUSEPROXY_H
#define UNTITLED1_WAREHOUSEPROXY_H

#include "IWarehouseAccess.h"
#include "User.h"
#include <memory>

class WarehouseProxy : public IWarehouseAccess {
public:
    WarehouseProxy(std::shared_ptr<IWarehouseAccess> realService, std::shared_ptr<User> currentUser);

    bool secureAddProduct(const std::string& sku, const std::string& name, int quantity, double price, const std::string& categoryName) override;
    bool secureRemoveProduct(const std::string& sku) override;

private:
    bool canPerformAction(const std::string& requiredRole) const;

    std::shared_ptr<IWarehouseAccess> realService;
    std::shared_ptr<User> currentUser;
};

#endif //UNTITLED1_WAREHOUSEPROXY_H
