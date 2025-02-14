#include "JoinPartyMenu.h"

#include "widget.h"

#include "Engine/Network/NetworkManager.h"

#include <QApplication>

JoinPartyMenu::JoinPartyMenu() : Menu() {
    setup();
}


void JoinPartyMenu::setup() {
    int widthButton = Widget::sceneData.width/3;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    addToGroup(background);

    int nbButtons = 3;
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

    playerName = new TextInput(middle, backgroudMenuY + heightButton * 2 + offset * 1, widthButton, heightButton, "Player name");
    playerName->setCornerRadius(15);
    addToGroup(playerName);

    ipAdress = new TextInput(middle, backgroudMenuY + heightButton * 2 + offset * 1, widthButton, heightButton, "IP Adress");
    ipAdress->setCornerRadius(15);
    addToGroup(ipAdress);

    joinButton = new Button("Join", middle, backgroudMenuY + heightButton * 3 + offset * 2, widthButton, heightButton);
    joinButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    joinButton->setCornerRadius(15);
    addToGroup(joinButton);

    backButton = new Button("Back", middle, backgroudMenuY + heightButton * 4 + offset * 3, widthButton, heightButton);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(joinButton, &Button::clicked, [this]() {
        Widget::sceneData.networkManager->setRole(NetworkManager::Client);
        Widget::sceneData.networkManager->joinServer("127.0.0.1", 12345, playerName->getText());

        Widget::sceneData.game->setPlayerName(playerName->getText());
    });

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("SoloSettingsMenu");
    });

    /*QObject::connect(Widget::sceneData.networkManager, &NetworkManager::stateChanged, [this](NetworkManager::State state) {
        qDebug() << "(0) Nouvel état du NetworkManager:" << state;

        if (!Widget::sceneData.menuManager->isCurrentMenu(this))
            return;

        qDebug() << "(1) Nouvel état du NetworkManager:" << state;

        if (state == NetworkManager::WaitServerToStart) {
            qDebug() << "WaitServerToStart:" << state;
            Widget::sceneData.menuManager->switchMenu("WaitingMenu");
        }
    });*/
}

void JoinPartyMenu::resize() {
    int widthButton = Widget::sceneData.width/3;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    int nbButtons = 3;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2; // Widget::sceneData.height * 4/6 + heightButton/2 + offset
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    int textInputWidth = widthButton/2;
    int textInputHeight = heightButton/2;
    playerName->setTextInputPos(middle, backgroudMenuY + heightButton * 0 + offset * 1);
    playerName->setTextInputSize(textInputWidth, textInputHeight);

    ipAdress->setTextInputPos(middle + textInputWidth, backgroudMenuY + heightButton * 0 + offset * 1);
    ipAdress->setTextInputSize(textInputWidth, textInputHeight);

    joinButton->setButtonPos(middle, backgroudMenuY + heightButton * 1 + offset * 1);
    joinButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(middle, backgroudMenuY + heightButton * 2 + offset * 2);
    backButton->setButtonSize(widthButton, heightButton);
}
