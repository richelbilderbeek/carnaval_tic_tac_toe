# Tests for the game, with code coverage measured in CI
# Run with: ./carnaval_tic_tac_toe_test

#-------------------------------------------------
#
# Project created by QtCreator 2019-03-02T15:21:37
#
#-------------------------------------------------

QT       += core gui

lessThan(QT_MAJOR_VERSION, 6): error("Carnaval Tic-Tac-Toe needs Qt 6")
QT += widgets

TARGET = carnaval_tic_tac_toe_test
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
        carnaval_tic_tac_toe_test.cpp \
        game_dialog.cpp

HEADERS += \
        game_dialog.h

FORMS += \
        game_dialog.ui

RESOURCES += \
    carnaval_tic_tac_toe.qrc

# Music is for the desktop version only: the web version is silent
!wasm {
    QT += multimedia
    RESOURCES += carnaval_tic_tac_toe_music.qrc
}

QT += testlib
CONFIG += console
CONFIG -= app_bundle
