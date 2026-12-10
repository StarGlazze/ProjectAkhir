QT       += core gui multimedia
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
CONFIG += c++17

INCLUDEPATH += $$PWD/src

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    src/game_logic.cpp \
    src/leaderboard.cpp \
    src/file_handler.cpp

HEADERS += \
    mainwindow.h \
    src/models.h \
    src/game_logic.h \
    src/leaderboard.h \
    src/file_handler.h

FORMS += \
    ui/mainwindow.ui

assets_debug.files = $$PWD/assets
assets_debug.path = $$OUT_PWD/debug

assets_release.files = $$PWD/assets
assets_release.path = $$OUT_PWD/release

COPIES += assets_debug assets_release