#include "InGameSettingsMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

InGameSettingsMenu::InGameSettingsMenu() : Menu() {
    setup();
}

void InGameSettingsMenu::setup() {
    soundButton = new Button("Sound",0,0,200,200);
    soundButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    soundButton->setCornerRadius(15);

    displayButton = new Button("Display",0,0,200,200);
    displayButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    displayButton->setCornerRadius(15);

    languageButton = new Button("Language",0,0,200,200);
    languageButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    languageButton->setCornerRadius(15);

    controlButton = new Button("Control",0,0,200,200);
    controlButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    controlButton->setCornerRadius(15);

    backButton = new Button("Back",0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addItem(soundButton,0,0);
    addItem(displayButton,1,0);
    addItem(languageButton,2,0);
    addItem(controlButton,3,0);
    addItem(backButton,4,0);

    QObject::connect(soundButton, &Button::clicked, []() {
        qDebug() << "Accéder aux paramètres de son";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameSoundSettingsMenu");
    });

    QObject::connect(displayButton, &Button::clicked, []() {
        qDebug() << "Accéder aux paramètres d'affichage";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameDisplaySettingsMenu");
    });

    QObject::connect(languageButton, &Button::clicked, []() {
        qDebug() << "Accéder aux paramètres de langue";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameLanguageSettingsMenu");
    });

    QObject::connect(controlButton, &Button::clicked, []() {
        qDebug() << "Accéder aux paramètres de Controle";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameControlSettingsMenu");
    });

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu de pause";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("PauseMenu");
    });
}

void InGameSettingsMenu::resize() {

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    /*backgroundMenu->setPanelPos(viewX + middle - offset/2, viewY + backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    soundButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + offset/2);
    soundButton->setButtonSize(widthButton, heightButton);

    displayButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton + offset * 1);
    displayButton->setButtonSize(widthButton, heightButton);

    languageButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton * 2 + offset * 1.5);
    languageButton->setButtonSize(widthButton, heightButton);

    controlButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton * 3 + offset * 2);
    controlButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton * 4 + offset * 2.5);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void InGameSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {

    }
    else if(Widget::sceneData.language == "FR")
    {

    }
}
