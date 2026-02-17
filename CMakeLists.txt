cmake_minimum_required(VERSION 3.16)

project(HardGame VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(Qt6 REQUIRED COMPONENTS QuickControls2)
find_package(Qt6 REQUIRED COMPONENTS Test)

qt_standard_project_setup(REQUIRES 6.8)

file(GLOB_RECURSE CORE
    src/core/*.cpp
    src/core/*.h
)

file(GLOB_RECURSE UTIL
    src/util/*.cpp
    src/util/*.h
)

file(GLOB_RECURSE WINDOW
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    src/window/*.qml
)

file(GLOB_RECURSE CONTROL
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    src/control/*.qml
)

file(GLOB_RECURSE TEST
    test/*cpp
)

qt_add_executable(appHardGame
    ${CORE}
    ${UTIL}
)

qt_add_qml_module(appHardGame
    URI HardGame
    QML_FILES
        ${WINDOW}
        ${CONTROL}
)

qt_add_executable(appHardGameTest
    ./src/core/enumlist.cpp
    ./src/core/enumlist.h
    ./src/core/logger.cpp
    ./src/core/logger.h
    ./src/core/windowmanager.cpp
    ./src/core/windowmanager.h
    ${UTIL}
    ${TEST}
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appHardGame PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appHardGame
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appHardGame
    PRIVATE Qt6::Quick
)
target_link_libraries(appHardGame PRIVATE Qt6::QuickControls2)

target_include_directories(appHardGame PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
)

include(GNUInstallDirs)
install(TARGETS appHardGame
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)



set_target_properties(appHardGameTest PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appHardGame
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appHardGameTest
    PRIVATE Qt6::Quick Qt6::Test
)
target_link_libraries(appHardGameTest PRIVATE Qt6::QuickControls2)

target_include_directories(appHardGameTest PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
)

include(GNUInstallDirs)
install(TARGETS appHardGameTest
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
