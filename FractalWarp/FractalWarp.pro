QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    src/InstructionParser.cpp \
    src/VarIdTable.cpp \
    src/fractalwidget.cpp \
    src/intsructions.cpp \
    src/turtleContext.cpp

HEADERS += \
    inc/FractalBounds.h \
    inc/InstructionParser.h \
    inc/Turtle.h \
    inc/TurtleManager.h \
    inc/VarIdTable.h \
    inc/ViewportManager.h \
    inc/fractalwidget.h \
    inc/intsructions.h \
    inc/turtleContext.h \
    mainwindow.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
