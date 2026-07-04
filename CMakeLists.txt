cmake_minimum_required(VERSION 3.16)
project(BankVision VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql Charts PrintSupport)

set(SOURCES
    main.cpp
    models/Client.cpp
    models/TransactionUtils.cpp
    models/CompteBancaire.cpp
    models/Pret.cpp
    models/Banque.cpp
    data/DataManager.cpp
    controllers/AuthController.cpp
    controllers/CompteController.cpp
    controllers/StatController.cpp
    views/FenetreConnexion.cpp
    views/FenetreTableauBord.cpp
    views/FenetreOperations.cpp
    views/FenetreStatistiques.cpp
    views/widgets/GraphiqueSolde.cpp
    views/widgets/CamembertDepenses.cpp
    views/widgets/IndicateurSolde.cpp
    resources/resources.qrc
)

set(HEADERS
    models/Client.h
    models/CompteBancaire.h
    models/Transaction.h
    models/Pret.h
    models/Banque.h
    data/DataManager.h
    controllers/AuthController.h
    controllers/CompteController.h
    controllers/StatController.h
    views/FenetreConnexion.h
    views/FenetreTableauBord.h
    views/FenetreOperations.h
    views/FenetreStatistiques.h
    views/widgets/GraphiqueSolde.h
    views/widgets/CamembertDepenses.h
    views/widgets/IndicateurSolde.h
)

add_executable(BankVision ${SOURCES} ${HEADERS})

target_include_directories(BankVision PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(BankVision PRIVATE
    Qt6::Widgets
    Qt6::Sql
    Qt6::Charts
    Qt6::PrintSupport
)

# Copie du dossier data (contiendra la base SQLite generee au runtime)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/data)
