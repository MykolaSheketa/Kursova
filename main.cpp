#include <iostream>
#include <iomanip>
#include <memory>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <sstream>
#include <unordered_map>
#include <string>
#include <limits>

#include "Warehouse.h"
#include "Menu.h"
#include "MenuAction.h"
#include "ConsoleUtils.h" // Still used for menu actions
#include "StorageManager.h"
#include "User.h"
#include "RealWarehouseService.h"
#include "WarehouseProxy.h"
#include "WarehouseReportVisitor.h"

// --- Safe Input Utilities for Login ---
void clearInputBuffer() {
    // Clears the error flags on std::cin
    std::cin.clear();
    // Discards all characters in the input buffer until a newline is found
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printProductDetails(const std::shared_ptr<Product>& product) {
    if (product) {
        std::cout << "Product Found: " << product->getName() << std::endl;
        std::cout << "  SKU: " << product->getSku() << std::endl;
        std::cout << "  Quantity: " << product->getQuantity() << std::endl;
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "  Price: $" << product->getPrice() << std::endl;
        if (product->getCategory()) {
            std::cout << "  Category: " << product->getCategory()->getName()
                      << " (Aisle: " << product->getCategory()->getAisleLocation() << ")" << std::endl;
        }
    } else {
        std::cout << "Product not found." << std::endl;
    }
}

// In-memory user registry
void setupUserDatabase(std::unordered_map<int, std::shared_ptr<User>>& db) {
    db[101] = std::make_shared<User>(101, "AdminUser", "admin123", "Admin");
    db[102] = std::make_shared<User>(102, "WorkerUser", "work123", "Worker");
}

// --- Refactored Login Flow ---
std::shared_ptr<User> login(const std::unordered_map<int, std::shared_ptr<User>>& userDatabase) {
    while (true) {
        std::cout << "\n--- Warehouse Management System Login ---" << std::endl;
        int badgeId;
        std::string password;

        std::cout << "Enter Badge ID: ";
        if (!(std::cin >> badgeId)) {
            std::cout << "Invalid numeric format! Please enter a number.\n";
            clearInputBuffer(); // Clear the failed input state and buffer
            continue;
        }
        clearInputBuffer(); // CRITICAL: Clears the '\n' so the password getline works!

        std::cout << "Enter Password: ";
        std::getline(std::cin, password);

        auto it = userDatabase.find(badgeId);
        if (it != userDatabase.end() && it->second->password == password) {
            std::cout << "[Login Successful!] Welcome, " << it->second->username << "!\n";
            return it->second;
        }

        std::cout << "[Authentication Failed] Invalid Badge ID or Password. Please try again.\n";
    }
}

int main() {
    // Setup user database
    std::unordered_map<int, std::shared_ptr<User>> userDatabase;
    setupUserDatabase(userDatabase);

    // Main application loop (allows for logout and re-login)
    while (true) {
        std::shared_ptr<User> activeUser = login(userDatabase);

        // Setup warehouse and services for the logged-in user
        Warehouse warehouse;
        StorageManager storageManager("data");
        storageManager.loadData(warehouse);

        auto realService = std::make_shared<RealWarehouseService>(warehouse);
        auto warehouseProxy = std::make_shared<WarehouseProxy>(realService, activeUser);

        Menu mainMenu("Main Menu");

        // Menu Actions
        auto addNewProductAction = [&]() {
            std::cout << "--- Add New Product ---" << std::endl;
            std::string sku = ConsoleUtils::readString("Enter SKU: ");
            if (warehouse.findProductBySku(sku)) {
                std::cout << "Error: A product with this SKU already exists." << std::endl;
                return;
            }
            std::string name = ConsoleUtils::readString("Enter Product Name: ");
            int quantity = ConsoleUtils::readInt("Enter Quantity: ");
            double price = ConsoleUtils::readDouble("Enter Price: ");
            std::string categoryName = ConsoleUtils::readString("Enter Category Name: ");

            auto category = warehouse.findCategoryByName(categoryName);
            if (!category) {
                std::cout << "Category '" << categoryName << "' not found. Let's create it." << std::endl;
                std::string aisle = ConsoleUtils::readString("Enter Aisle Location for new category: ");
                warehouse.addCategory(categoryName, aisle);
                std::cout << "Category '" << categoryName << "' created." << std::endl;
            }

            if (warehouseProxy->secureAddProduct(sku, name, quantity, price, categoryName)) {
                std::cout << "Product added successfully!" << std::endl;
            }
        };

        auto removeProductAction = [&]() {
            std::cout << "--- Remove Product ---" << std::endl;
            std::string sku = ConsoleUtils::readString("Enter SKU to remove: ");
            if (warehouseProxy->secureRemoveProduct(sku)) {
                std::cout << "Product removed successfully." << std::endl;
            }
        };

        auto findProductAction = [&warehouse]() {
            std::cout << "--- Find Product by SKU ---" << std::endl;
            std::string sku = ConsoleUtils::readString("Enter SKU to find: ");
            auto product = warehouse.findProductBySku(sku);
            printProductDetails(product);
        };

        auto displayInventoryAction = [&warehouse]() {
            std::cout << "--- Current Inventory Stock ---" << std::endl;
            const auto& inventory = warehouse.getInventory();
            if (inventory.empty()) {
                std::cout << "The warehouse is empty." << std::endl;
                return;
            }
            std::cout << std::left << std::setw(15) << "SKU" << std::setw(25) << "Name" << std::setw(10) << "Quantity" << std::setw(10) << "Price" << std::setw(20) << "Category" << std::setw(15) << "Aisle" << std::endl;
            std::cout << std::string(95, '-') << std::endl;
            for (const auto& [sku, product] : inventory) {
                std::cout << std::left << std::setw(15) << product->getSku() << std::setw(25) << product->getName() << std::setw(10) << product->getQuantity() << std::fixed << std::setprecision(2) << std::setw(10) << product->getPrice() << std::setw(20) << product->getCategory()->getName() << std::setw(15) << product->getCategory()->getAisleLocation() << std::endl;
            }
        };

        auto generateReportAction = [&warehouse]() {
            std::cout << "--- Generate Warehouse Report ---" << std::endl;
            WarehouseReportVisitor visitor;
            warehouse.accept(visitor);
            visitor.printReport();
        };

        mainMenu.addComponent(std::make_shared<MenuAction>("Add New Product", addNewProductAction));
        mainMenu.addComponent(std::make_shared<MenuAction>("Remove Product", removeProductAction));
        mainMenu.addComponent(std::make_shared<MenuAction>("Find Product by SKU", findProductAction));
        mainMenu.addComponent(std::make_shared<MenuAction>("Display Inventory Stock", displayInventoryAction));
        mainMenu.addComponent(std::make_shared<MenuAction>("Generate Warehouse Report", generateReportAction));

        // The execute method will now handle the inner loop, and exiting it (choice 0) will bring us back to the login prompt.
        mainMenu.execute();

        // Save data on logout
        storageManager.saveData(warehouse);
        std::cout << "You have been logged out. Data saved." << std::endl;

        // Ask if the user wants to exit the entire application
        std::cout << "Do you want to exit the application completely? (y/n): ";
        char exitChoice;
        std::cin >> exitChoice;
        clearInputBuffer(); // Clear buffer after reading the char
        if (exitChoice == 'y' || exitChoice == 'Y') {
            break; // Exit the main application loop
        }
    }

    std::cout << "Exiting Warehouse Management System. Goodbye!" << std::endl;
    return 0;
}
