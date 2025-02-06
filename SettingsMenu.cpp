#include "SettingsMenu.h"

#include "MenuManager.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SettingsMenu::SettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

void SettingsMenu::setup() {
    QColor transparentColor(0, 0, 0, 0);
    QColor darkgrayColor(200, 200, 200, 255);
    QColor grayColor(115, 115, 115, 255);

    background = new Panel(0, 0, 300, 400, Qt::darkGray);
    background->setTexture(":/textures/water.png");
    addToGroup(background);

    settingButton = new Button("", 0, 0, 50, 50);
    settingButton->setColors(transparentColor, transparentColor, nullptr);
    settingButton->setTexture(":/textures/engrenage.png");
    addToGroup(settingButton);


    soundButton = new Button("Son", 60, 10, 150, 40);
    soundButton->setColors(darkgrayColor, grayColor, Qt::white);
    addToGroup(soundButton);

    displayButton = new Button("Affichage", 60, 55, 150, 40);
    displayButton->setColors(darkgrayColor, grayColor, Qt::white);
    addToGroup(displayButton);

    languageButton = new Button("Langue", 60, 60+40, 150, 40);
    languageButton->setColors(darkgrayColor, grayColor, Qt::white);
    addToGroup(languageButton);

    controlButton = new Button("Control", 60, 105+40, 150, 40);
    controlButton->setColors(darkgrayColor, grayColor, Qt::white);
    addToGroup(controlButton);

    backButton = new Button("Retour", 60, 150+40, 150, 40);
    backButton->setColors(darkgrayColor, grayColor, Qt::white);
    addToGroup(backButton);





/*
    volumeLabel = new Text("Volume", 150, 120, 16);
    addToGroup(volumeLabel);

    volumeSlider = new Slider(250, 120, 200, 10);
    addToGroup(volumeSlider);

    nameLabel = new Text("Pseudo", 150, 180, 16);
    addToGroup(nameLabel);

    nameInput = new TextInput(250, 170, 200, 30);
    addToGroup(nameInput);
*/
    QObject::connect(soundButton, &Button::clicked, []() {
        qDebug() << "Accéder aux paramètres de son";
        Widget::sceneData.menuManager->switchMenu("SoundSettingsMenu");

    });

    QObject::connect(displayButton, &Button::clicked, []() {
        qDebug() << "Accéder aux paramètres d'affichage";
        Widget::sceneData.menuManager->switchMenu("DisplaySettingsMenu");
    });

    QObject::connect(languageButton, &Button::clicked, []() {
        qDebug() << "Accéder aux paramètres de langue";
    });

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });

    QObject::connect(volumeSlider, &Slider::valueChanged, [](float value) {
        qDebug() << "Volume réglé à :" << value;
    });

    QObject::connect(nameInput, &TextInput::textChanged, [](const QString &text) {
        qDebug() << "Pseudo changé :" << text;
    });
}
