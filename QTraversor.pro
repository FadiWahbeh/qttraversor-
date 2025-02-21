QT       += core gui widgets multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Engine/Inputs/InputManager.cpp \
    Engine/Menus/SplashScreen.cpp \
    Engine/Network/NetworkManager.cpp \
    Engine/Network/Packet.cpp \
    Engine/Network/Packets/MapDataPacket.cpp \
    Engine/Network/Packets/PlayerNamePacket.cpp \
    Engine/Network/Packets/PlayerPosPacket.cpp \
    Engine/Sounds/SoundManager.cpp \
    Engine/Widgets/Button.cpp \
    Game/Game.cpp \
    Game/HUD.cpp \
    Game/Map.cpp \
    Game/MapGenerator/DungeonProceduralGenerator.cpp \
    Game/MapGenerator/ProceduralGenerationAlgorithms.cpp \
    Game/MapGenerator/SimpleRandomWalkDungeonGenerator.cpp \
    Game/Menus/ControlSettingsMenu.cpp \
    Engine/Widgets/MultiChoiceButton.cpp \
    Game/Menus/DisplaySettingsMenu.cpp \
    Engine/Widgets/Checkbox.cpp \
    Game/Menus/InGameControlSettingsMenu.cpp \
    Game/Menus/InGameDisplaySettingsMenu.cpp \
    Game/Menus/InGameLanguageSettingsMenu.cpp \
    Game/Menus/InGameLoadMenu.cpp \
    Game/Menus/InGameSaveMenu.cpp \
    Game/Menus/InGameSettingsMenu.cpp \
    Game/Menus/InGameSoundSettingsMenu.cpp \
    Game/Menus/JoinPartyMenu.cpp \
    Game/Menus/LanguageSettingsMenu.cpp \
    Game/Menus/LoadMenu.cpp \
    Game/Menus/MainMenu.cpp \
    Game/Menus/CreatePartyMenu.cpp \
    Engine/Menus/Menu.cpp \
    Engine/Menus/MenuManager.cpp \
    Engine/Widgets/Panel.cpp \
    Game/Menus/MultiSettingsMenu.cpp \
    Game/Menus/PauseMenu.cpp \
    Game/Menus/SaveMenu.cpp \
    Game/Menus/SettingsMenu.cpp \
    Engine/Widgets/Slider.cpp \
    Game/Menus/SoloGameMenu.cpp \
    Game/Menus/SoloSettingsMenu.cpp \
    Game/Menus/SoundSettingsMenu.cpp \
    Engine/Widgets/Text.cpp \
    Engine/Widgets/TextInput.cpp \
    Game/Menus/WaitingMenu.cpp \
    Game/MiniMap.cpp \
    Game/Menus/TutoMenu.cpp \
    Game/Player.cpp \
    main.cpp \
    widget.cpp

HEADERS += \
    Engine/Inputs/InputManager.h \
    Engine/Menus/SplashScreen.h \
    Engine/Network/NetworkManager.h \
    Engine/Network/Packet.h \
    Engine/Network/Packets/MapDataReceivedPacket.h \
    Engine/Network/Packets/MapInfosPacket.h \
    Engine/Network/Packets/PickKeyPacket.h \
    Engine/Network/Packets/PlayerDisconnectedPacket.h \
    Engine/Network/Packets/PlayerNamePacket.h \
    Engine/Network/Packets/PlayerPosPacket.h \
    Engine/Network/Packets/StartGamePacket.h \
    Engine/Network/Packets/WaitToServerStartPacket.h \
    Engine/Sounds/SoundManager.h \
    Engine/Widgets/Button.h \
    Engine/Widgets/Item.h \
    Game/Decor.h \
    Game/Game.h \
    Game/HUD.h \
    Game/Map.h \
    Game/MapGenerator/DungeonProceduralGenerator.h \
    Game/MapGenerator/ProceduralGenerationAlgorithms.h \
    Game/MapGenerator/SimpleRandomWalkDungeonGenerator.h \
    Game/MapGenerator/WallByteTypes.h \
    Game/Menus/ControlSettingsMenu.h \
    Engine/Widgets/MultiChoiceButton.h \
    Game/Menus/DisplaySettingsMenu.h \
    Engine/Widgets/Checkbox.h \
    Game/Menus/InGameControlSettingsMenu.h \
    Game/Menus/InGameDisplaySettingsMenu.h \
    Game/Menus/InGameLanguageSettingsMenu.h \
    Game/Menus/InGameLoadMenu.h \
    Game/Menus/InGameSaveMenu.h \
    Game/Menus/InGameSettingsMenu.h \
    Game/Menus/InGameSoundSettingsMenu.h \
    Game/Menus/JoinPartyMenu.h \
    Game/Menus/LanguageSettingsMenu.h \
    Game/Menus/LoadMenu.h \
    Game/Menus/MainMenu.h \
    Game/Menus/CreatePartyMenu.h \
    Engine/Menus/Menu.h \
    Engine/Menus/MenuManager.h \
    Engine/Widgets/Panel.h \
    Game/Menus/MultiSettingsMenu.h \
    Game/Menus/PauseMenu.h \
    Game/Menus/SaveMenu.h \
    Game/Menus/SettingsMenu.h \
    Engine/Widgets/Slider.h \
    Game/Menus/SoloGameMenu.h \
    Game/Menus/SoloSettingsMenu.h \
    Game/Menus/SoundSettingsMenu.h \
    Engine/Widgets/Text.h \
    Engine/Widgets/TextInput.h \
    Game/Menus/WaitingMenu.h \
    Game/MiniMap.h \
    Game/Menus/TutoMenu.h \
    Game/Menus/test.h \
    Game/Player.h \
    Game/Trap.h \
    widget.h

FORMS += \
    widget.ui

# TRANSLATIONS +=

# CONFIG += lupdate
# CONFIG += lrelease
# CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources/resources.qrc
