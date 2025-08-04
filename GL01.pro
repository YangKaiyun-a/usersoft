QT       += core gui
QT       += sql
QT       += network

unix {
    QT  += mqtt
}


greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

CONFIG += debug_and_release

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

INCLUDEPATH += src
INCLUDEPATH += src/frame
INCLUDEPATH += src/controller
INCLUDEPATH += src/log
INCLUDEPATH += src/account
INCLUDEPATH += src/utils
INCLUDEPATH += src/data
INCLUDEPATH += src/customcontrols
INCLUDEPATH += src/hcscitoolkits
INCLUDEPATH += src/table

include(src/log/log.pri)
include(src/account/account.pri)
include(src/controller/controller.pri)
include(src/frame/frame.pri)
include(src/utils/utils.pri)
include(src/data/data.pri)
include(src/customcontrols/customcontrols.pri)
include(src/hcscitoolkits/hcscitoolkits.pri)
include(src/table/table.pri)


SOURCES += \
    src/application.cpp \
    src/main.cpp

HEADERS += \
    src/application.h \

RESOURCES += \
    res.qrc

QMAKE_CC += -g
QMAKE_CXX += -g
QMAKE_LINK += -g

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


win32: LIBS += -L$$PWD/lib/ -lQt5Mqtt

INCLUDEPATH += $$PWD/include
DEPENDPATH += $$PWD/include
