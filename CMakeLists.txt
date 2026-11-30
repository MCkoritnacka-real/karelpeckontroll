cmake_minimum_required(VERSION 3.16)

project(kotol_control VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)


qt_add_executable(appkotol_control
    main.cpp
)

qt_add_qml_module(appkotol_control
    URI kotol_control
    VERSION 1.0
    QML_FILES
        Main.qml
SOURCES controllogic
.h
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appkotol_control PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appkotol_control
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appkotol_control
    PRIVATE Qt6::Quick
)

include(GNUInstallDirs)
install(TARGETS appkotol_control
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
