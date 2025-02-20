#include "SoloSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

SoloSettingsMenu::SoloSettingsMenu() : Menu() {
    setup();
}

void SoloSettingsMenu::setup() {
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

    backgroundMenu = new Panel(middle - offset/2, backgroudMenuY, widthButton + offset, backgroudMenuHeight);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    newGameButton = new Button("New Game", middle, backgroudMenuY + offset, widthButton, heightButton);
    newGameButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    newGameButton->setCornerRadius(15);
    addToGroup(newGameButton);

    loadSaveButton = new Button("Load Save", middle, backgroudMenuY + offset + heightButton + offset/2, widthButton, heightButton);
    loadSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    loadSaveButton->setCornerRadius(15);
    addToGroup(loadSaveButton);

    backButton = new Button("Back", middle, backgroudMenuY + offset + heightButton * 2 + offset, widthButton, heightButton);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(newGameButton, &Button::clicked, []() {
        qDebug() << "Choix des paramètres de partie";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SoloGameMenu");
    });

    QObject::connect(loadSaveButton, &Button::clicked, []() {
        qDebug() << "Charger une sauvegarde";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("LoadMenu");
    });

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void SoloSettingsMenu::resize()
{
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 3;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    /*background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    newGameButton->setButtonPos(middle, backgroudMenuY + offset);
    newGameButton->setButtonSize(widthButton, heightButton);

    loadSaveButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2);
    loadSaveButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void SoloSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        newGameButton->setText("Create Game");
        loadSaveButton->setText("Load Game");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        newGameButton->setText("Créer une partie");
        loadSaveButton->setText("Charger partie");
        backButton->setText("Retour");
    }
};
