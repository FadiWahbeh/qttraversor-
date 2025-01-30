#include "SettingsMenu.h"

#include "MenuManager.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SettingsMenu::SettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

void SettingsMenu::setup() {
    background = new Panel(100, 50, 400, 300, Qt::darkGray);
    background->setTexture(":/textures/water.png");
    addToGroup(background);

    title = new Text("Paramètres", 200, 60, 24);
    addToGroup(title);

    volumeLabel = new Text("Volume", 150, 120, 16);
    addToGroup(volumeLabel);

    volumeSlider = new Slider(250, 120, 200, 10);
    addToGroup(volumeSlider);

    nameLabel = new Text("Pseudo", 150, 180, 16);
    addToGroup(nameLabel);

    nameInput = new TextInput(250, 170, 200, 30);
    addToGroup(nameInput);

    backButton = new Button("Retour", 200, 280, 100, 50);
    addToGroup(backButton);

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
