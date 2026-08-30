cmake_minimum_required(VERSION 3.19)
project(BLEDongle_UIApp LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(BLEDongle_UIApp
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    brand.cpp
    brand.h
    identitymark.cpp
    identitymark.h
    coreclient.cpp
    coreclient.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared/i18n.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared/i18n.h
)

if (TARGET BLEDongle_ConsoleApp)
    add_dependencies(BLEDongle_UIApp BLEDongle_ConsoleApp)
    target_compile_definitions(BLEDongle_UIApp PRIVATE
        "BLEDONGLE_CONSOLE_EXECUTABLE=\"$<TARGET_FILE:BLEDongle_ConsoleApp>\"")
endif()

qt_add_translations(
    TARGETS BLEDongle_UIApp
    TS_FILES
        BLEDongle_UIApp_en_GB.ts
        BLEDongle_UIApp_zh_TW.ts
        BLEDongle_UIApp_zh_CN.ts
        BLEDongle_UIApp_fr.ts
        BLEDongle_UIApp_de.ts
        BLEDongle_UIApp_es.ts
        BLEDongle_UIApp_it.ts
        BLEDongle_UIApp_nl.ts
        BLEDongle_UIApp_pt_BR.ts
        BLEDongle_UIApp_ja.ts
        BLEDongle_UIApp_ko.ts
)

target_include_directories(BLEDongle_UIApp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared
)

target_link_libraries(BLEDongle_UIApp
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS BLEDongle_UIApp
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET BLEDongle_UIApp
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
