QT       += core gui multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Biar #include "models.h" bisa langsung dipanggil tanpa nulis "src/models.h"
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

# Otomatis copy folder assets ke direktori build saat aplikasi di-Run
assets_files.files = $$PWD/assets
assets_files.path = $$OUT_PWD
COPIES += assets_files