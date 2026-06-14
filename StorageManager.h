#ifndef UNTITLED1_STORAGEMANAGER_H
#define UNTITLED1_STORAGEMANAGER_H

#include <filesystem>
#include "Warehouse.h"

class StorageManager {
public:
    explicit StorageManager(std::filesystem::path dataDirectory);

    void saveData(const Warehouse& warehouse) const;
    void loadData(Warehouse& warehouse) const;

private:
    void ensureDirectoryExists() const;

    std::filesystem::path productsFilePath;
    std::filesystem::path categoriesFilePath;
    std::filesystem::path dataDirectory;
};

#endif //UNTITLED1_STORAGEMANAGER_H
