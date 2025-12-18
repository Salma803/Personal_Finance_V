cmake_minimum_required(VERSION 3.16)

project(FinanceApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql LinguistTools)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql LinguistTools)

# Fichiers sources du modèle métier
set(MODEL_METIER_SOURCES
    model_metier/Utilisateur.cpp
    model_metier/Compte.cpp
    model_metier/CompteCourant.cpp
    model_metier/CompteEpargne.cpp
    model_metier/Operation.cpp
    model_metier/Revenu.cpp
    model_metier/Depense.cpp
    model_metier/Categorie.cpp
    model_metier/Budget.cpp
    model_metier/Transfert.cpp
)

set(MODEL_METIER_HEADERS
    model_metier/Utilisateur.h
    model_metier/Compte.h
    model_metier/CompteCourant.h
    model_metier/CompteEpargne.h
    model_metier/Operation.h
    model_metier/Revenu.h
    model_metier/Depense.h
    model_metier/Categorie.h
    model_metier/Budget.h
    model_metier/Transfert.h
    model_metier/Frequence.h
)

# Fichiers sources de la base de données
set(DATABASE_SOURCES
    database/DatabaseManager.cpp
    database/OperationRepository.cpp
    database/CompteRepository.cpp
    database/UserRepository.cpp
    database/CategoryRepository.cpp
    database/TransfertRepository.cpp
    database/BudgetRepository.cpp
    database/RecurringOperationRepository.cpp
)

set(DATABASE_HEADERS
    database/DatabaseManager.h
    database/OperationRepository.h
    database/CompteRepository.h
    database/UserRepository.h
    database/CategoryRepository.h
    database/TransfertRepository.h
    database/BudgetRepository.h
    database/RecurringOperationRepository.h
)

# Fichiers sources des modèles Qt
set(QT_MODELS_SOURCES
    qt_models/OperationTableModel.cpp
    qt_models/CompteListModel.cpp
)

set(QT_MODELS_HEADERS
    qt_models/OperationTableModel.h
    qt_models/CompteListModel.h
)

# Fichiers sources de l'interface utilisateur
set(UI_SOURCES
    ui/MainWindow.cpp
)

set(UI_HEADERS
    ui/MainWindow.h
)

set(UI_FORMS
    ui/MainWindow.ui
    ui/TransferDialog.ui
    ui/AddExpenseDialog.ui
    ui/AddIncomeDialog.ui
)

set(TS_FILES Personal_Finance_V_en_GB.ts)

set(PROJECT_SOURCES
    main.cpp
    ${MODEL_METIER_SOURCES}
    ${MODEL_METIER_HEADERS}
    ${DATABASE_SOURCES}
    ${DATABASE_HEADERS}
    ${QT_MODELS_SOURCES}
    ${QT_MODELS_HEADERS}
    ${UI_SOURCES}
    ${UI_HEADERS}
    ${UI_FORMS}
    ${TS_FILES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(FinanceApp
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )

    qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
else()
    if(ANDROID)
        add_library(FinanceApp SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(FinanceApp
            ${PROJECT_SOURCES}
        )
    endif()

    qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
endif()

target_link_libraries(FinanceApp PRIVATE 
    Qt${QT_VERSION_MAJOR}::Widgets 
    Qt${QT_VERSION_MAJOR}::Sql
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.FinanceApp)
endif()

set_target_properties(FinanceApp PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS FinanceApp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(FinanceApp)
endif()
