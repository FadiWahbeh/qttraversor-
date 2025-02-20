#include "MultiSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

MultiSettingsMenu::MultiSettingsMenu() : Menu() {
    setup();
}

void MultiSettingsMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");


    createPartyButton = new Button("Create Party", 0,0,200,200);
    createPartyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    createPartyButton->setCornerRadius(15);


    joinPartyButton = new Button("Join Party", 0,0,200,200);
    joinPartyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    joinPartyButton->setCornerRadius(15);


    backButton = new Button("Back", 0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);


    /*numberPanel = new Panel(middle, (heightButton + 5) * 2, widthButton, heightButton);
    numberPanel->setTexture(":/textures/gris_clair.png");
    numberPanel->setCornerRadius(15);
    addToGroup(numberPanel);

    difficultyPanel = new Panel(middle, (heightButton + 5) * 3, widthButton, heightButton);
    difficultyPanel->setTexture(":/textures/gris_clair.png");
    difficultyPanel->setCornerRadius(15);
    addToGroup(difficultyPanel);

    mapLevelPanel = new Panel(middle, (heightButton + 5) * 4 , widthButton, heightButton);
    mapLevelPanel->setTexture(":/textures/gris_clair.png");
    mapLevelPanel->setCornerRadius(15);
    addToGroup(mapLevelPanel);

    numberText = new Text("number", middle + 5, (heightButton + 5) * 2 + heightButton / 3, 16);
    addToGroup(numberText);

    difficultyText = new Text("Difficulty", middle + 5, (heightButton + 5) * 3 + heightButton / 3, 16);
    addToGroup(difficultyText);

    mapLevelText = new Text("Map/Level", middle + 5, (heightButton + 5) * 4 + heightButton / 3, 16);
    addToGroup(mapLevelText);*/

    addToGroup(background);
    addItem(createPartyButton,0,0);
    addItem(joinPartyButton,1,0);
    addItem(backButton,2,0);

    QObject::connect(createPartyButton, &Button::clicked, []() {
        qDebug() << "Création de la partie";
        Widget::sceneData.soundManager->playSound("start");
        Widget::sceneData.networkManager->setRole(NetworkManager::Server);
        Widget::sceneData.networkManager->startServer(12345);

        Widget::sceneData.menuManager->switchMenu("CreatePartyMenu");
    });

    QObject::connect(joinPartyButton, &Button::clicked, []() {
        qDebug() << "Connexion à la partie";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("JoinPartyMenu");
    });

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void MultiSettingsMenu::resize()
{

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    /*background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    createPartyButton->setButtonPos(middle, backgroudMenuY + offset);
    createPartyButton->setButtonSize(widthButton, heightButton);

    joinPartyButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2);
    joinPartyButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void MultiSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        createPartyButton->setText("Create Party");
        joinPartyButton->setText("Join Party");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        createPartyButton->setText("Créer partie");
        joinPartyButton->setText("Rejoindre partie");
        backButton->setText("Retour");
    }
};
