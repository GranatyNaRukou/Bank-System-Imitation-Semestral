cmake_minimum_required(VERSION 3.20)

project(BankSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(BankSystem WIN32
    main.cpp
    gui/BankWindow.cpp

    core/Bank.cpp

    models/Account.cpp
    models/CheckingAcc.cpp
    models/Client.cpp
    models/SavingsAcc.cpp
    models/Transaction.cpp

    services/FileService.cpp
    services/InputValidator.cpp

    utils/IdGenerator.cpp
    utils/TimeUtils.cpp
)

target_link_libraries(BankSystem PRIVATE user32 gdi32)
