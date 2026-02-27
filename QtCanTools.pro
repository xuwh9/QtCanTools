QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h \
    zlgcan_x64/canframe.h \
    zlgcan_x64/config.h \
    zlgcan_x64/typedef.h \
    zlgcan_x64/zlgcan.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

INCLUDEPATH += $$PWD/zlgcan_x64

LIBS += $$PWD/zlgcan_x64/zlgcan.lib

win32:CONFIG(debug, debug|release) {
    QMAKE_POST_LINK += copy /Y $$shell_path($$PWD\\zlgcan_x64\\zlgcan.dll) $$shell_path($$OUT_PWD\\debug\\)
} else:win32 {
    QMAKE_POST_LINK += copy /Y $$shell_path($$PWD\\zlgcan_x64\\zlgcan.dll) $$shell_path($$OUT_PWD\\release\\)
}

DISTFILES += \
    zlgcan_x64/zlgcan.dll \
    zlgcan_x64/zlgcan.lib
