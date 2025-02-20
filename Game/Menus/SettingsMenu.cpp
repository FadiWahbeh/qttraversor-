#include "SettingsMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SettingsMenu::SettingsMenu() : Menu() {
    setup();
}

void SettingsMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/7 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    addToGroup(background);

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
        Widget::sceneData.menuManager->switchMenu("SoundSettingsMenu");
    });

    QObject::connect(displayButton, &Button::clicked, []() {
        qDebug() << "Accéder aux paramètres d'affichage";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("DisplaySettingsMenu");
    });

    QObject::connect(languageButton, &Button::clicked, []() {
        qDebug() << "Accéder aux paramètres de langue";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("LanguageSettingsMenu");
    });

    QObject::connect(controlButton, &Button::clicked, []() {
        qDebug() << "Accéder aux paramètres de Controle";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("ControlSettingsMenu");
    });

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void SettingsMenu::resize()
{
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 5;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    /*background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    soundButton->setButtonPos(middle, backgroudMenuY + offset + offset/2);
    soundButton->setButtonSize(widthButton, heightButton);

    displayButton->setButtonPos(middle, backgroudMenuY + offset + (heightButton + offset/2));
    displayButton->setButtonSize(widthButton, heightButton);

    languageButton->setButtonPos(middle, backgroudMenuY + offset + 2 * heightButton + offset/2);
    languageButton->setButtonSize(widthButton, heightButton);

    controlButton->setButtonPos(middle, backgroudMenuY + offset + 3 * heightButton + offset/2);
    controlButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(middle, backgroudMenuY + offset + 4 * heightButton + offset/2);
    backButton->setButtonSize(widthButton, heightButton);*/

}

void SettingsMenu::changeLanguage(){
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
};
