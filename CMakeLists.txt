cmake_minimum_required(VERSION 3.16)

project(DadJokeDashboard VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # for clangd i nvim

find_package(Qt6 REQUIRED COMPONENTS Quick Network)

qt_standard_project_setup(REQUIRES 6.10)

# Content of downloaded design from Figma to Qt or similar
if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

qt_add_executable(appDadJokeDashboard
    src/main.cpp
)

qt_add_qml_module(appDadJokeDashboard
    URI DadJokeDashboard
    QML_FILES
        qml/Main.qml
	qml/AppButton.qml
	qml/JokeCard.qml
	qml/StatsRow.qml
	qml/JokeDelegate.qml
	qml/DetailPanel.qml
    SOURCES
        src/api/apiclient.h
        src/api/apiclient.cpp
        src/api/jokeservice.h
        src/api/jokeservice.cpp
        src/core/jokecontroller.h
        src/core/jokecontroller.cpp
        src/core/jokemodel.h
        src/core/jokemodel.cpp

)

# The generated QML type registration includes headers by file name only
target_include_directories(appDadJokeDashboard PRIVATE src/api src/core)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appDadJokeDashboard PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appDadJokeDashboard
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appDadJokeDashboard
    PRIVATE Qt6::Quick Qt6::Network
)

include(GNUInstallDirs)
install(TARGETS appDadJokeDashboard
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
