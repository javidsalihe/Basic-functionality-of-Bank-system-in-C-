cmake_minimum_required(VERSION 3.30)
project(bankSystem-c++)

set(CMAKE_CXX_STANDARD 20)

add_executable(bank_c main.cpp
        header/Run.h
        source/Run.cpp
        header/Bank.h
        source/Bank.cpp
        header/Account.h
        source/Account.cpp
        header/Transaction.h
        source/Transaction.cpp
        header/Customer.h
        source/Customer.cpp
        header/Entity.h
        source/Entity.cpp
        header/FileManager.h
        source/FileManager.cpp)
