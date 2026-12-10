QT += widgets

CONFIG += c++17
TEMPLATE = app
TARGET = ValidationDemo

# Контекст сообщения (файл, строка, функция) должен сохраняться и в итоговой
# сборке: иначе в журнале Release вместо места события будут прочерки.
DEFINES += QT_MESSAGELOGCONTEXT

SOURCES += \
    main.cpp \
    logger.cpp \
    codevalidator.cpp \
    statistics.cpp \
    mainwindow.cpp

HEADERS += \
    logger.h \
    codevalidator.h \
    statistics.h \
    mainwindow.h

msvc: QMAKE_CXXFLAGS += /utf-8
