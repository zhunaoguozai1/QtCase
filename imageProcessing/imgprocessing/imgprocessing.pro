TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        6_10.cpp \
        6_11.cpp \
        main.cpp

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
