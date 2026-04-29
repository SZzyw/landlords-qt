cmake_minimum_required(VERSION 3.16)

project(landlords VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Multimedia)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        musiccontroller.cpp
        musiccontroller.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(landlords
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        biddingcontroller.h biddingcontroller.cpp
        buttonpaneldecider.h buttonpaneldecider.cpp
        buttongroup.h buttongroup.cpp buttongroup.ui
        card.h card.cpp
        cardpanel.h cardpanel.cpp
        cards.h cards.cpp
        deck.h deck.cpp
        gamecontroll.h gamecontroll.cpp
        gameflowhost.h
        gameroundstarter.h gameroundstarter.cpp
        gamescenewidgets.h gamescenewidgets.cpp
        gamescenerenderer.h gamescenerenderer.cpp
        gamesession.h gamesession.cpp
        handinfo.h handinfo.cpp
        handlogic.h handlogic.cpp
        mybutton.h mybutton.cpp
        player.h player.cpp
        playcontroller.h playcontroller.cpp
        robot.h robot.cpp
        scoresnapshot.h scoresnapshot.cpp
        scorerepository.h scorerepository.cpp
        seatstate.h seatstate.cpp
        tablelayout.h tablelayout.cpp
        turnorder.h turnorder.cpp
        turntimercontroller.h turntimercontroller.cpp
        userplayer.h userplayer.cpp
        res.qrc

    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET landlords APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(landlords SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(landlords
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(landlords PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Multimedia)
target_include_directories ( landlords PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.landlords)
endif()
set_target_properties(landlords PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS landlords
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(landlords)
endif()
