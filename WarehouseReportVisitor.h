#ifndef UNTITLED1_WAREHOUSEREPORTVISITOR_H
#define UNTITLED1_WAREHOUSEREPORTVISITOR_H

#include "IInventoryVisitor.h"
#include "Product.h"
#include <map>
#include <string>

class WarehouseReportVisitor : public IInventoryVisitor {
public:
    void visit(const Product& product) override;
    void printReport() const;
    void saveReport(const std::string& path) const;

private:
    double totalValue = 0.0;
    int totalItemsCount = 0;
    std::map<std::string, int> productsPerCategory;
};

#endif //UNTITLED1_WAREHOUSEREPORTVISITOR_H
