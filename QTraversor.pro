QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Button.cpp \
    DisplaySettingsMenu.cpp \
    Checkbox.cpp \
    DropdownMenu.cpp \
    MainMenu.cpp \
    Menu.cpp \
    MenuManager.cpp \
    Panel.cpp \
    SettingsMenu.cpp \
    Slider.cpp \
    SoundSettingsMenu.cpp \
    Text.cpp \
    TextInput.cpp \
    main.cpp \
    widget.cpp

HEADERS += \
    Button.h \
    DisplaySettingsMenu.h \
    Checkbox.h \
    DropdownMenu.h \
    MainMenu.h \
    Menu.h \
    MenuManager.h \
    Panel.h \
    SettingsMenu.h \
    Slider.h \
    SoundSettingsMenu.h \
    Text.h \
    TextInput.h \
    widget.h

FORMS += \
    widget.ui

TRANSLATIONS += \
    QTraversor_fr_FR.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc \
    resources/resources.qrc
