#include "WarehouseProxy.h"
#include <iostream>

WarehouseProxy::WarehouseProxy(std::shared_ptr<IWarehouseAccess> realService, std::shared_ptr<User> currentUser)
    : realService(std::move(realService)), currentUser(std::move(currentUser)) {}

bool WarehouseProxy::secureAddProduct(const std::string& sku, const std::string& name, int quantity, double price, const std::string& categoryName) {
    if (canPerformAction("Worker")) {
        return realService->secureAddProduct(sku, name, quantity, price, categoryName);
    }
    std::cout << "Error: Operation unauthorized for your role!" << std::endl;
    return false;
}

bool WarehouseProxy::secureRemoveProduct(const std::string& sku) {
    if (canPerformAction("Admin")) {
        return realService->secureRemoveProduct(sku);
    }
    std::cout << "Error: Operation unauthorized for your role!" << std::endl;
    return false;
}

bool WarehouseProxy::canPerformAction(const std::string& requiredRole) const {
    if (!currentUser) return false;
    if (currentUser->role == "Admin") {
        return true;
    }
    return currentUser->role == requiredRole;
}
