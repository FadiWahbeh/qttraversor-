#include "SettingsMenu.h"

#include "Engine/Menus/MenuManager.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SettingsMenu::SettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

void SettingsMenu::setup() {
    QColor transparentColor(0, 0, 0, 0);

    background = new Panel(0, 0, 300, 400, Qt::darkGray);
    background->setTexture(":/textures/water.png");
    addToGroup(background);

    settingButton = new Button("", 0, 0, 50, 50);
    settingButton->setColors(transparentColor, transparentColor, Qt::white);
    settingButton->setTexture(":/textures/engrenage.png", "", "");
    addToGroup(settingButton);

    soundButton = new Button("Son", 60, 10, 150, 40);
    soundButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    soundButton->setTexture(":/textures/oui.png", ":/textures/water.png", ":/textures/wall.png");
    addToGroup(soundButton);

    displayButton = new Button("Affichage", 60, 55, 150, 40);
    displayButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    displayButton->setTexture(":/textures/oui.png", ":/textures/water.png", ":/textures/wall.png");
    addToGroup(displayButton);

    languageButton = new Button("Langue", 60, 60+40, 150, 40);
    languageButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    languageButton->setTexture(":/textures/oui.png", ":/textures/water.png", ":/textures/wall.png");
    addToGroup(languageButton);

    controlButton = new Button("Control", 60, 105+40, 150, 40);
    controlButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    controlButton->setTexture(":/textures/oui.png", ":/textures/water.png", ":/textures/wall.png");
    addToGroup(controlButton);

    backButton = new Button("Retour", 60, 150+40, 150, 40);
    backButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    backButton->setTexture(":/textures/oui.png", ":/textures/water.png", ":/textures/wall.png");
    addToGroup(backButton);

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
}
