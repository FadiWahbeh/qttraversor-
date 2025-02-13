#include "PauseMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

PauseMenu::PauseMenu() : Menu() {
    setup();
}

void PauseMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    int nbButtons = 4;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    backgroundMenu = new Panel(middle - offset/2, backgroudMenuY, widthButton + offset, backgroudMenuHeight);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    saveButton = new Button("Save", middle, backgroudMenuY + offset, widthButton, heightButton);
    saveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    saveButton->setCornerRadius(15);
    addToGroup(saveButton);

    loadSaveButton = new Button("Load Save", middle, backgroudMenuY + offset + heightButton + offset/2, widthButton, heightButton);
    loadSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    loadSaveButton->setCornerRadius(15);
    addToGroup(loadSaveButton);

    settingsButton = new Button("Settings", middle, backgroudMenuY + offset + 2 * heightButton + offset, widthButton, heightButton);
    settingsButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    settingsButton->setCornerRadius(15);
    addToGroup(settingsButton);

    mainMenuButton = new Button("Main Menu", middle, backgroudMenuY + offset + 3 * heightButton + offset * 3/2, widthButton, heightButton);
    mainMenuButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    mainMenuButton->setCornerRadius(15);
    addToGroup(mainMenuButton);

    // Si version avec l'engrenage :
    //     Il faut changer le nombre de boutton a 3 :
    //     int nbButtons = 4; -> int nbButtons = 3;

    // settingsButton = new Button("Settings", 0, 0, 60, 60);
    // settingsButton->setTexture(":/textures/gear.png", ":/textures/gear.png", "");
    // addToGroup(settingsButton);

    // mainMenuButton = new Button("Main Menu", middle, backgroudMenuY + offset + 2 * heightButton + offset, widthButton, heightButton);
    // mainMenuButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    // mainMenuButton->setCornerRadius(15);
    // addToGroup(mainMenuButton);

    QObject::connect(saveButton, &Button::clicked, []() {
        qDebug() << "Sauvegarde du jeu...";
        //Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.menuManager->switchMenu("SaveMenu");
    });

    QObject::connect(loadSaveButton, &Button::clicked, []() {
        qDebug() << "Charger une sauvegarde";
        //Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.menuManager->switchMenu("LoadMenu");
    });

    QObject::connect(settingsButton, &Button::clicked, []() {
        qDebug() << "Settings";
        //Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(mainMenuButton, &Button::clicked, []() {
        //Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.menuManager->switchMenu("MainMenu");
        //Widget::sceneData.game->unloadMap();
    });
}

void PauseMenu::resize() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 4;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    saveButton->setButtonPos(middle, backgroudMenuY + offset);
    saveButton->setButtonSize(widthButton, heightButton);

    loadSaveButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2);
    loadSaveButton->setButtonSize(widthButton, heightButton);

    settingsButton->setButtonPos(middle, backgroudMenuY + offset + 2 * heightButton + offset);
    settingsButton->setButtonSize(widthButton, heightButton);

    mainMenuButton->setButtonPos(middle, backgroudMenuY + offset + 3 * heightButton + offset * 3/2);
    mainMenuButton->setButtonSize(widthButton, heightButton);

    // Si version avec l'engrenage :
    //     Il faut changer le nombre de boutton a 3 :
    // //     int nbButtons = 4; -> int nbButtons = 3;

    // settingsButton->setButtonPos(0, 0);
    // settingsButton->setButtonSize(60, 60);

    // mainMenuButton->setButtonPos(middle, backgroudMenuY + offset + 2 * heightButton + offset);
    // mainMenuButton->setButtonSize(widthButton, heightButton);
}


