QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    animationmanager.cpp \
    animationscene.cpp \
    buffer.cpp \
    component.cpp \
    datapersistence.cpp \
    generalcleanthread.cpp \
    generallogsthread.cpp \
    generalstatsthread.cpp \
    logger.cpp \
    main.cpp \
    mainwindow.cpp \
    pipemanager.cpp \
    product.cpp \
    productioncontroller.cpp \
    producttracker.cpp \
    productwidget.cpp \
    station.cpp \
    threadmanager.cpp

HEADERS += \
    animationmanager.h \
    animationscene.h \
    buffer.h \
    component.h \
    datapersistence.h \
    generalcleanthread.h \
    generallogsthread.h \
    generalstatsthread.h \
    logger.h \
    mainwindow.h \
    pipemanager.h \
    product.h \
    productioncontroller.h \
    producttracker.h \
    productwidget.h \
    station.h \
    threadmanager.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
