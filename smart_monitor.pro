QT += widgets

CONFIG += c++17
OPENCV_ROOT = /opt/homebrew/opt/opencv@4

INCLUDEPATH += $$OPENCV_ROOT/include/opencv4
LIBS += -L$$OPENCV_ROOT/lib -lopencv_dnn -lopencv_core -lopencv_imgcodecs -lopencv_imgproc -lopencv_highgui -lopencv_videoio

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    widget.cpp \
    yolo_demo_test/yolodemo.cpp

HEADERS += \
    widget.h \
    yolo_demo_test/yolodemo.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    Picture/bus.jpg \
    video/test-video.mp4 \
    yolo_demo_test/README.md
