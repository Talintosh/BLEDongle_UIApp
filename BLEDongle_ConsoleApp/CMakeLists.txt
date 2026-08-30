cmake_minimum_required(VERSION 3.19)
project(BLEDongle_ConsoleApp LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core LinguistTools)

qt_standard_project_setup()

qt_add_executable(BLEDongle_ConsoleApp
    main.cpp
    console.h
    core.cpp
    core.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared/i18n.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared/i18n.h
)

qt_add_translations(
    TARGETS BLEDongle_ConsoleApp
    TS_FILES
        BLEDongle_ConsoleApp_en_GB.ts
        BLEDongle_ConsoleApp_zh_TW.ts
        BLEDongle_ConsoleApp_zh_CN.ts
        BLEDongle_ConsoleApp_fr.ts
        BLEDongle_ConsoleApp_de.ts
        BLEDongle_ConsoleApp_es.ts
        BLEDongle_ConsoleApp_it.ts
        BLEDongle_ConsoleApp_nl.ts
        BLEDongle_ConsoleApp_pt_BR.ts
        BLEDongle_ConsoleApp_ja.ts
        BLEDongle_ConsoleApp_ko.ts
)

target_include_directories(BLEDongle_ConsoleApp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared
)

target_link_libraries(BLEDongle_ConsoleApp
    PRIVATE
        Qt::Core
)

install(TARGETS BLEDongle_ConsoleApp
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
