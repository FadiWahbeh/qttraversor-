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
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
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

    QObject::connect(playerName, &TextInput::textChanged, [](const QString &text) {
        Widget::sceneData.game->setPlayerName(text);
    });

    QObject::connect(joinButton, &Button::clicked, [this]() {
        Widget::sceneData.networkManager->setRole(NetworkManager::Client);
        Widget::sceneData.networkManager->joinServer(ipAdress->getText(), 12345, playerName->getText());
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SoloSettingsMenu");
    });
}

void JoinPartyMenu::resize() {
    int widthButton = Widget::sceneData.width/3;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    int nbButtons = 3;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    /*background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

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
    backButton->setButtonSize(widthButton, heightButton);*/
}

void JoinPartyMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        playerName->setText("Player Name");
        joinButton->setText("Join");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        playerName->setText("Nom joueur");
        joinButton->setText("Rejoindre");
        backButton->setText("Retour");
    }
};
