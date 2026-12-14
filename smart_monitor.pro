QT += widgets sql core multimedia multimediawidgets

CONFIG += c++17
macx: QMAKE_INFO_PLIST = $$PWD/Info.plist
isEmpty(OPENCV_ROOT) {
    OPENCV_ROOT = $$(OPENCV_ROOT)
}
isEmpty(OPENCV_ROOT) {
    OPENCV_ROOT = /opt/homebrew/opt/opencv@4
}

INCLUDEPATH += $$OPENCV_ROOT/include/opencv4
LIBS += -L$$OPENCV_ROOT/lib -lopencv_dnn -lopencv_core -lopencv_imgcodecs -lopencv_imgproc -lopencv_highgui -lopencv_videoio

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    controller/cameracontroller.cpp \
    controller/logcontroller.cpp \
    controller/logincontroller.cpp \
    controller/recordingcontroller.cpp \
    controller/storagecontroller.cpp \
    controller/videocontroller.cpp \
    main.cpp \
    model/cameradevicemodel.cpp \
    model/cameraworker.cpp \
    model/dbconn.cpp \
    model/detectionworker.cpp \
    model/logmodel.cpp \
    model/recordingmodel.cpp \
    model/usermodel.cpp \
    model/videomodel.cpp \
    view/camerapreview.cpp \
    view/floatingcapturebutton.cpp \
    view/imagedetailwidget.cpp \
    view/loginwindow.cpp \
    view/logreviewwindow.cpp \
    view/mainwindow.cpp \
    view/monitormainwindow.cpp \
    view/movingdetectvideoreviewwindow.cpp \
    view/normalvideoreviewwindow.cpp \
    view/settingwindow.cpp \
    view/topandunder.cpp \
    view/videoplayerwidget.cpp \
    widget.cpp \
    yolo_demo_test/yolodemo.cpp

HEADERS += \
    controller/cameracontroller.h \
    controller/logcontroller.h \
    controller/logincontroller.h \
    controller/recordingcontroller.h \
    controller/storagecontroller.h \
    controller/videocontroller.h \
    model/cameradevicemodel.h \
    model/cameraworker.h \
    model/dbconn.h \
    model/detectionworker.h \
    model/logmodel.h \
    model/recordingmodel.h \
    model/usermodel.h \
    model/videomodel.h \
    view/camerapreview.h \
    view/floatingcapturebutton.h \
    view/imagedetailwidget.h \
    view/loginwindow.h \
    view/logreviewwindow.h \
    view/mainwindow.h \
    view/monitormainwindow.h \
    view/movingdetectvideoreviewwindow.h \
    view/normalvideoreviewwindow.h \
    view/settingwindow.h \
    view/topandunder.h \
    view/videoplayerwidget.h \
    widget.h \
    yolo_demo_test/yolodemo.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    Picture/bus.jpg \
    README.md \
    README.zh-CN.md \
    config.example.ini \
    controller/README.md \
    model/README.md \
    models/README.md \
    view/README.md \
    yolo_demo_test/README.md

RESOURCES += \
    icons/icons.qrc \
    styles/styles.qrc
