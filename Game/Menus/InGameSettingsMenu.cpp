#include "InGameSettingsMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

InGameSettingsMenu::InGameSettingsMenu() : Menu() {
    setup();
}

void InGameSettingsMenu::setup() {

    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    int nbButtons = 5;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    backgroundMenu = new Panel(middle - offset/2, backgroudMenuY, widthButton + offset, backgroudMenuHeight);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    soundButton = new Button("Sound",middle, heightButton + 5, widthButton, heightButton);
    soundButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    soundButton->setCornerRadius(15);
    addToGroup(soundButton);

    displayButton = new Button("Display",middle, (heightButton + 5) * 2, widthButton, heightButton);
    displayButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    displayButton->setCornerRadius(15);
    addToGroup(displayButton);

    languageButton = new Button("Language",middle, (heightButton + 5) * 3, widthButton, heightButton);
    languageButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    languageButton->setCornerRadius(15);
    addToGroup(languageButton);

    controlButton = new Button("Control",middle, (heightButton + 5) * 4, widthButton, heightButton);
    controlButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    controlButton->setCornerRadius(15);
    addToGroup(controlButton);

    backButton = new Button("Back",middle, (heightButton + 5) * 5, widthButton, heightButton);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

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
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 5;
    int offset = 30;
    int backgroudMenuHeight = offset/2 + (heightButton + offset/2) * nbButtons;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    int viewX = -Widget::sceneData.view->viewportTransform().dx();
    int viewY = -Widget::sceneData.view->viewportTransform().dy();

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
        soundButton->setText("Sound");
        displayButton->setText("Display");
        languageButton->setText("Language");
        controlButton->setText("Control");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        soundButton->setText("Son");
        displayButton->setText("Affichage");
        languageButton->setText("Langue");
        controlButton->setText("Contrôle");
        backButton->setText("Retour");
    }
}
