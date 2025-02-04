#include "SettingsMenu.h"

#include "MenuManager.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SettingsMenu::SettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

void SettingsMenu::setup() {
    background = new Panel(100, 50, 400, 400, Qt::darkGray);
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

    soundButton = new Button("Son", 200, 210, 150, 40);
    soundButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    addToGroup(soundButton);

    displayButton = new Button("Affichage", 200, 250, 150, 40);
    displayButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    addToGroup(displayButton);

    languageButton = new Button("Langue", 200, 330, 150, 40);
    languageButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    addToGroup(languageButton);

    controlButton = new Button("Control", 200, 290, 150, 40);
    controlButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    addToGroup(controlButton);

    backButton = new Button("Retour", 200, 380, 150, 50);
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

    QObject::connect(volumeSlider, &Slider::valueChanged, [](float value) {
        qDebug() << "Volume réglé à :" << value;
    });

    QObject::connect(nameInput, &TextInput::textChanged, [](const QString &text) {
        qDebug() << "Pseudo changé :" << text;
    });
}
