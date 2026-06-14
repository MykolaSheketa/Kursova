#ifndef UNTITLED1_WAREHOUSE_H
#define UNTITLED1_WAREHOUSE_H

#include <string>
#include <memory>
#include <unordered_map>
#include <map>
#include "Product.h"
#include "Category.h"
#include "IInventoryVisitor.h"

class Warehouse {
public:
    Warehouse() = default;

    void accept(IInventoryVisitor& visitor) const;

    void addCategory(const std::string& name, const std::string& aisleLocation);
    std::shared_ptr<Category> findCategoryByName(const std::string& name);

    bool addProduct(const std::string& sku, const std::string& name, int quantity, double price, const std::string& categoryName);
    bool removeProduct(const std::string& sku);
    std::shared_ptr<Product> findProductBySku(const std::string& sku);
    bool updateStockQuantity(const std::string& sku, int newQuantity);
    const std::unordered_map<std::string, std::shared_ptr<Product>>& getInventory() const;
    const std::map<std::string, std::shared_ptr<Category>>& getCategoryCatalog() const;


private:
    std::unordered_map<std::string, std::shared_ptr<Product>> inventory;
    std::map<std::string, std::shared_ptr<Category>> categoryCatalog;
};

#endif //UNTITLED1_WAREHOUSE_H
