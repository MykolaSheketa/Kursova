#ifndef UNTITLED1_REALWAREHOUSESERVICE_H
#define UNTITLED1_REALWAREHOUSESERVICE_H

#include "IWarehouseAccess.h"
#include "Warehouse.h"

class RealWarehouseService : public IWarehouseAccess {
public:
    explicit RealWarehouseService(Warehouse& warehouse);

    bool secureAddProduct(const std::string& sku, const std::string& name, int quantity, double price, const std::string& categoryName) override;
    bool secureRemoveProduct(const std::string& sku) override;

private:
    Warehouse& warehouse;
};

#endif //UNTITLED1_REALWAREHOUSESERVICE_H
