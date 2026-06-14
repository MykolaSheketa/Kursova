#include "Warehouse.h"

void Warehouse::accept(IInventoryVisitor& visitor) const {
    for (const auto& [sku, product] : inventory) {
        product->accept(visitor);
    }
}

void Warehouse::addCategory(const std::string& name, const std::string& aisleLocation) {
    auto category = std::make_shared<Category>(name, aisleLocation);
    categoryCatalog[name] = category;
}

std::shared_ptr<Category> Warehouse::findCategoryByName(const std::string& name) {
    auto it = categoryCatalog.find(name);
    if (it != categoryCatalog.end()) {
        return it->second;
    }
    return nullptr;
}

bool Warehouse::addProduct(const std::string& sku, const std::string& name, int quantity, double price, const std::string& categoryName) {
    auto category = findCategoryByName(categoryName);
    if (category == nullptr) {
        return false; // Category not found
    }
    auto product = std::make_shared<Product>(sku, name, quantity, price, category);
    inventory[sku] = product;
    return true;
}

bool Warehouse::removeProduct(const std::string& sku) {
    auto it = inventory.find(sku);
    if (it != inventory.end()) {
        inventory.erase(it);
        return true;
    }
    return false;
}

std::shared_ptr<Product> Warehouse::findProductBySku(const std::string& sku) {
    auto it = inventory.find(sku);
    if (it != inventory.end()) {
        return it->second;
    }
    return nullptr;
}

bool Warehouse::updateStockQuantity(const std::string& sku, int newQuantity) {
    auto product = findProductBySku(sku);
    if (product) {
        product->setQuantity(newQuantity);
        return true;
    }
    return false;
}

const std::unordered_map<std::string, std::shared_ptr<Product>>& Warehouse::getInventory() const {
    return inventory;
}

const std::map<std::string, std::shared_ptr<Category>>& Warehouse::getCategoryCatalog() const {
    return categoryCatalog;
}
