cmake_minimum_required(VERSION 3.16)

project(BankVision)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql Charts)

add_executable(BankVision
    main.cpp

    views/FenetreConnexion.cpp
    views/FenetreTableauBord.cpp
    views/FenetreOperations.cpp
    views/FenetreStatistiques.cpp

    controllers/AuthController.cpp
    controllers/CompteController.cpp
    controllers/StatController.cpp

    models/Client.cpp
    models/CompteBancaire.cpp
    models/Transaction.cpp
    models/Pret.cpp
    models/Banque.cpp

    data/DataManager.cpp

    resources/resources.qrc
)

target_link_libraries(BankVision
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::Charts
)