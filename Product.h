#ifndef UNTITLED1_PRODUCT_H
#define UNTITLED1_PRODUCT_H

#include <string>
#include <memory>
#include "Category.h"
#include "IInventoryVisitor.h"

class Product {
public:
    Product(std::string sku, std::string name, int quantity, double price, std::shared_ptr<Category> category);

    Product(const Product&) = delete;
    Product& operator=(const Product&) = delete;

    Product(Product&&) noexcept;
    Product& operator=(Product&&) noexcept;

    void accept(IInventoryVisitor& visitor) const;

    const std::string &getSku() const;
    const std::string &getName() const;
    int getQuantity() const;
    double getPrice() const;
    std::shared_ptr<Category> getCategory() const;

    void setName(const std::string &name);
    void setQuantity(int quantity);
    void setPrice(double price);
    void setCategory(std::shared_ptr<Category> category);

private:
    std::string sku;
    std::string name;
    int quantity;
    double price;
    std::shared_ptr<Category> category;
};

#endif //UNTITLED1_PRODUCT_H
