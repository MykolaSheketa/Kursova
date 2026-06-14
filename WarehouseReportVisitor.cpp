#include "WarehouseReportVisitor.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>

void WarehouseReportVisitor::visit(const Product& product) {
    totalValue += product.getPrice() * product.getQuantity();
    totalItemsCount += product.getQuantity();
    if (product.getCategory()) {
        productsPerCategory[product.getCategory()->getName()]++;
    }
}

void WarehouseReportVisitor::printReport() const {
    std::cout << "--- Warehouse Inventory Report ---" << std::endl;
    std::cout << "Total Inventory Value: $" << std::fixed << std::setprecision(2) << totalValue << std::endl;
    std::cout << "Total Number of Items: " << totalItemsCount << std::endl;
    std::cout << "--- Products per Category ---" << std::endl;
    for (const auto& [category, count] : productsPerCategory) {
        std::cout << "- " << category << ": " << count << " product type(s)" << std::endl;
    }
    std::cout << "---------------------------------" << std::endl;
}

void WarehouseReportVisitor::saveReport(const std::string& path) const {
    std::ofstream reportFile(path);
    if (!reportFile) {
        std::cerr << "Error: Could not open report file for writing." << std::endl;
        return;
    }

    time_t now = time(0);
    char* dt = ctime(&now);

    reportFile << "--- Warehouse Inventory Report ---" << std::endl;
    reportFile << "Generated on: " << dt;
    reportFile << "---------------------------------" << std::endl;
    reportFile << "Total Inventory Value: $" << std::fixed << std::setprecision(2) << totalValue << std::endl;
    reportFile << "Total Number of Items: " << totalItemsCount << std::endl;
    reportFile << "--- Products per Category ---" << std::endl;
    for (const auto& [category, count] : productsPerCategory) {
        reportFile << "- " << category << ": " << count << " product type(s)" << std::endl;
    }
    reportFile << "---------------------------------" << std::endl;
    reportFile.close();
    std::cout << "Report saved to " << path << std::endl;
}
