cmake_minimum_required(VERSION 3.10...3.28)
project(untitled1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(untitled1
        main.cpp
        Category.cpp
        Product.cpp
        Warehouse.cpp
        Menu.cpp
        MenuAction.cpp
        ConsoleUtils.cpp
        StorageManager.cpp
        RealWarehouseService.cpp
        WarehouseProxy.cpp
        WarehouseReportVisitor.cpp
)
