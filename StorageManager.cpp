#include "StorageManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

StorageManager::StorageManager(std::filesystem::path dataDirectory)
    : dataDirectory(std::move(dataDirectory)) {
    productsFilePath = this->dataDirectory / "products.txt";
    categoriesFilePath = this->dataDirectory / "categories.txt";
}

void StorageManager::ensureDirectoryExists() const {
    if (!std::filesystem::exists(dataDirectory)) {
        std::filesystem::create_directories(dataDirectory);
    }
}

void StorageManager::saveData(const Warehouse& warehouse) const {
    ensureDirectoryExists();

    // Save categories
    std::ofstream categoriesFile(categoriesFilePath);
    if (!categoriesFile) {
        std::cerr << "Error: Could not open categories file for writing." << std::endl;
        return;
    }
    for (const auto& [name, category] : warehouse.getCategoryCatalog()) {
        categoriesFile << category->getName() << ";" << category->getAisleLocation() << std::endl;
    }
    categoriesFile.close();

    // Save products
    std::ofstream productsFile(productsFilePath);
    if (!productsFile) {
        std::cerr << "Error: Could not open products file for writing." << std::endl;
        return;
    }
    for (const auto& [sku, product] : warehouse.getInventory()) {
        productsFile << product->getSku() << ";"
                     << product->getName() << ";"
                     << product->getQuantity() << ";"
                     << product->getPrice() << ";"
                     << (product->getCategory() ? product->getCategory()->getName() : "")
                     << std::endl;
    }
    productsFile.close();
}

void StorageManager::loadData(Warehouse& warehouse) const {
    if (!std::filesystem::exists(categoriesFilePath) || !std::filesystem::exists(productsFilePath)) {
        std::cout << "No existing data found. Starting with a fresh warehouse." << std::endl;
        return;
    }

    // Load categories
    std::ifstream categoriesFile(categoriesFilePath);
    if (!categoriesFile) {
        std::cerr << "Error: Could not open categories file for reading." << std::endl;
        return;
    }
    std::string line;
    while (std::getline(categoriesFile, line)) {
        std::stringstream ss(line);
        std::string name, aisle;
        if (std::getline(ss, name, ';') && std::getline(ss, aisle, ';')) {
            warehouse.addCategory(name, aisle);
        }
    }
    categoriesFile.close();

    // Load products
    std::ifstream productsFile(productsFilePath);
    if (!productsFile) {
        std::cerr << "Error: Could not open products file for reading." << std::endl;
        return;
    }
    while (std::getline(productsFile, line)) {
        std::stringstream ss(line);
        std::string sku, name, categoryName;
        int quantity;
        double price;
        std::string temp;

        if (std::getline(ss, sku, ';') &&
            std::getline(ss, name, ';') &&
            std::getline(ss, temp, ';') &&
            (std::stringstream(temp) >> quantity) &&
            std::getline(ss, temp, ';') &&
            (std::stringstream(temp) >> price) &&
            std::getline(ss, categoryName, ';')) {
            warehouse.addProduct(sku, name, quantity, price, categoryName);
        }
    }
    productsFile.close();
}
