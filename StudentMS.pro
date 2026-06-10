QT += core gui widgets
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
CONFIG += c++17
TARGET = StudentMS
TEMPLATE = app
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    studentdialog.cpp \
    chartwidget.cpp
HEADERS += \
    mainwindow.h \
    studentdialog.h \
    chartwidget.h \
    student.h \
    reports.h