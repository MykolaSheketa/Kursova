#include "Product.h"
#include <utility>

Product::Product(std::string sku, std::string name, int quantity, double price, std::shared_ptr<Category> category)
    : sku(std::move(sku)), name(std::move(name)), quantity(quantity), price(price), category(std::move(category)) {}

Product::Product(Product&& other) noexcept
    : sku(std::move(other.sku)),
      name(std::move(other.name)),
      quantity(other.quantity),
      price(other.price),
      category(std::move(other.category)) {
}

Product& Product::operator=(Product&& other) noexcept {
    if (this != &other) {
        sku = std::move(other.sku);
        name = std::move(other.name);
        quantity = other.quantity;
        price = other.price;
        category = std::move(other.category);
    }
    return *this;
}

void Product::accept(IInventoryVisitor& visitor) const {
    visitor.visit(*this);
}

const std::string &Product::getSku() const {
    return sku;
}

const std::string &Product::getName() const {
    return name;
}

int Product::getQuantity() const {
    return quantity;
}

double Product::getPrice() const {
    return price;
}

std::shared_ptr<Category> Product::getCategory() const {
    return category;
}

void Product::setName(const std::string &name) {
    this->name = name;
}

void Product::setQuantity(int quantity) {
    this->quantity = quantity;
}

void Product::setPrice(double price) {
    this->price = price;
}

void Product::setCategory(std::shared_ptr<Category> category) {
    this->category = std::move(category);
}
