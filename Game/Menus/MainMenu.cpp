#include "MainMenu.h"

#include "Engine/Menus/MenuManager.h"

#include "widget.h"

#include <QApplication>

MainMenu::MainMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

MainMenu::~MainMenu() {

}

void MainMenu::setup() {
    settingsButton = new Button("", 0, 0, 50, 50);
    settingsButton->setColors(Qt::transparent, Qt::transparent, Qt::transparent);
    settingsButton->setTexture(":/textures/engrenage.png", "", "");
    addToGroup(settingsButton);

    playButton = new Button(QObject::tr("Play"), 200, 75, 200, 75);
    playButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    playButton->setTexture(":/textures/oui.png", ":/textures/water.png", ":/textures/wall.png");
    playButton->setCornerRadius(15);
    addToGroup(playButton);

    aboutButton = new Button("About", 200, 80+75, 200, 75);
    aboutButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    aboutButton->setTexture(":/textures/oui.png", ":/textures/water.png", ":/textures/wall.png");
    aboutButton->setCornerRadius(15);
    addToGroup(aboutButton);

    exitButton = new Button("Quit", 200, 160+75, 200, 75);
    exitButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    exitButton->setTexture(":/textures/oui.png", ":/textures/water.png", ":/textures/wall.png");
    exitButton->setCornerRadius(15);
    addToGroup(exitButton);

    QObject::connect(playButton, &Button::clicked, []() {
        qDebug() << "Lancer le jeu";
    });

    QObject::connect(settingsButton, &Button::clicked, []() {
        qDebug() << "Ouvrir les paramètres";

        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(exitButton, &Button::clicked, []() {
        qDebug() << "Quitter le jeu";

        QApplication::quit();
    });
}
