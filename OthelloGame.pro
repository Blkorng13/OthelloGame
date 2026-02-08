QT += core gui widgets

CONFIG += c++17
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    othellogame.cpp \
    othelloscene.cpp \
    othellotile.cpp \
    startgamedialog.cpp \
    leaderboardmanager.cpp \
    leaderboarddialog.cpp

HEADERS += \
    mainwindow.h \
    othellogame.h \
    othelloscene.h \
    othellotile.h \
    startgamedialog.h \
    leaderboardmanager.h \
    leaderboarddialog.h \
    diskcolor.h

FORMS += \
    mainwindow.ui \
    startgamedialog.ui \
    leaderboarddialog.ui

