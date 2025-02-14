#include "CreatePartyMenu.h"

#include "widget.h"

#include "Engine/Network/Packets/StartGamePacket.h"

#include <QApplication>

CreatePartyMenu::CreatePartyMenu() : Menu() {
    setup();
}


void CreatePartyMenu::setup() {
    int widthButton = Widget::sceneData.width/3;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    addToGroup(background);

    int nbButtons = 5;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2; // Widget::sceneData.height * 4/6 + heightButton/2 + offset
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/nuage.png");
    addToGroup(background);

    backgroundMenu = new Panel(middle - offset/2, backgroudMenuY, widthButton + offset, backgroudMenuHeight);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    // settingsButton = new Button("", 0, 0, 60, 60);
    // settingsButton->setColors(Qt::transparent, Qt::transparent, Qt::transparent);
    // settingsButton->setTexture(":/textures/engrenage.png", ":/textures/engrenage_sombre.png", "");
    // addToGroup(settingsButton);

    startButton = new Button("Start Game", middle, backgroudMenuY + offset, widthButton, heightButton);
    startButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    addToGroup(startButton);

    mapText = new Text("Map", middle, backgroudMenuY + offset + heightButton + offset, 16);
    addToGroup(mapText);

    QStringList mapMultiChoiceOption = { "Map 1" };

    mapMultiChoiceButton = new MultiChoiceButton(middle + widthButton/2, backgroudMenuY + 2 * offset + heightButton, widthButton * 1/2, heightButton * 1/2, mapMultiChoiceOption);
    mapMultiChoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    addToGroup(mapMultiChoiceButton);

    difficultyText = new Text("Difficulty", middle, backgroudMenuY + offset + 2 * (heightButton + offset) - heightButton/4, 16);
    addToGroup(difficultyText);

    QStringList difficultyChoiceOption = { "Normal", "Hard", "Easy" };

    difficultyChoiceButton = new MultiChoiceButton(middle + widthButton/2, backgroudMenuY + 2 * offset + 2 * heightButton, widthButton * 1/2, heightButton * 1/2, difficultyChoiceOption);
    difficultyChoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    addToGroup(difficultyChoiceButton);

    playerName = new TextInput(middle, backgroudMenuY + heightButton * 3 + offset * 2, widthButton, heightButton);
    playerName->setCornerRadius(15);
    addToGroup(playerName);

    connectedPlayerCount = new Text("0/4", middle + widthButton/2, backgroudMenuY + heightButton * 3 + offset * 2, widthButton / 14);
    addToGroup(connectedPlayerCount);

    backButton = new Button("Back", middle, backgroudMenuY + heightButton * 4 + offset * 3, widthButton, heightButton);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(startButton, &Button::clicked, [this]() {
        qDebug() << "Lancement du jeu...";

        Widget::sceneData.game->setPlayerName(playerName->getText());

        Widget::sceneData.networkManager->addServerPlayer(playerName->getText());

        StartGamePacket startGamePacker(mapMultiChoiceButton->getCurrentOption(), Widget::sceneData.networkManager->getPlayerNames());
        Widget::sceneData.networkManager->sendToAll(startGamePacker);

        Widget::sceneData.menuManager->closeMenu();
        Widget::sceneData.game->loadMap(mapMultiChoiceButton->getCurrentOption(), Widget::sceneData.networkManager->getPlayerNames());

        qDebug() << Widget::sceneData.networkManager->getPlayerNames();
    });

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("SoloSettingsMenu");
    });

    QObject::connect(Widget::sceneData.networkManager, &NetworkManager::playerCountChanged, [this](int playerCount) {
        qDebug() << "Nombre de joueurs connectés :" << playerCount;

        connectedPlayerCount->setText(QString::number(playerCount) + "/4");
    });
}

void CreatePartyMenu::resize() {
    int widthButton = Widget::sceneData.width/3;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    int nbButtons = 5;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2; // Widget::sceneData.height * 4/6 + heightButton/2 + offset
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    startButton->setButtonPos(middle, backgroudMenuY + offset);
    startButton->setButtonSize(widthButton, heightButton);

    mapText->setTextPos(middle, backgroudMenuY + offset + heightButton + offset);
    mapMultiChoiceButton->setMultiChoiceButtonPos(middle + widthButton/2, backgroudMenuY + 2 * offset + heightButton);
    mapMultiChoiceButton->setMultiChoiceButtonSize(widthButton * 1/2, heightButton * 1/2);

    difficultyText->setTextPos(middle, backgroudMenuY + offset + 2 * (heightButton + offset) - heightButton/4);

    difficultyChoiceButton->setMultiChoiceButtonPos(middle + widthButton/2, backgroudMenuY + 2 * offset + 2 * heightButton);
    difficultyChoiceButton->setMultiChoiceButtonSize(widthButton * 1/2, heightButton * 1/2);

    int textInputWidth = Widget::sceneData.width/5;
    int textInputHeight = Widget::sceneData.height/8 - 5;
    int textInputMiddle = Widget::sceneData.width/2 -  textInputWidth/2;
    playerName->setTextInputPos(middle, backgroudMenuY + heightButton * 3 + offset * 2);
    playerName->setTextInputSize(textInputWidth, textInputHeight);

    connectedPlayerCount->setTextPos(middle, backgroudMenuY + heightButton * 3 + offset * 2);
    connectedPlayerCount->setFontSize(widthButton / 14);

    backButton->setButtonPos(middle, backgroudMenuY + heightButton * 4 + offset * 3);
    backButton->setButtonSize(widthButton, heightButton);
}
