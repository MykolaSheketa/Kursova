#include "RealWarehouseService.h"

RealWarehouseService::RealWarehouseService(Warehouse& warehouse) : warehouse(warehouse) {}

bool RealWarehouseService::secureAddProduct(const std::string& sku, const std::string& name, int quantity, double price, const std::string& categoryName) {
    return warehouse.addProduct(sku, name, quantity, price, categoryName);
}

bool RealWarehouseService::secureRemoveProduct(const std::string& sku) {
    return warehouse.removeProduct(sku);
}
