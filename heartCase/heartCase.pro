QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mybutton.cpp \
    widget.cpp

HEADERS += \
    mybutton.h \
    widget.h

FORMS += \
    widget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# 1. 配置 OpenCV 头文件路径6
INCLUDEPATH += E:/QT/opencv/build/include

# 2. 配置 OpenCV 库文件路径
LIBS += -LE:/QT/opencv/build/x64/vc16/lib

# 3. 根据编译模式（Debug/Release）自动链接对应库
contains(CONFIG, debug) {
    # Debug 模式：链接带 d 后缀的库（对应图中的 opencv_world4120d.lib）
    LIBS += -lopencv_world4120d
} else {
    # Release 模式：链接无 d 后缀的库（对应图中的 opencv_world4120.lib）
    LIBS += -lopencv_world4120
}

# 设置应用程序的图标
RC_ICONS += title.ico

RESOURCES += \
    images.qrc
