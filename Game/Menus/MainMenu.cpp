#include "MainMenu.h"

#include "widget.h"

#include <QApplication>

MainMenu::MainMenu() : Menu() {
    setup();
}

MainMenu::~MainMenu() {

}

void MainMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/nuage.png");
    addToGroup(background);

    settingsButton = new Button("", 0, 0, 60, 60);
    settingsButton->setColors(Qt::transparent, Qt::transparent, Qt::transparent);
    settingsButton->setTexture(":/textures/engrenage.png", ":/textures/engrenage_sombre.png", "");
    addToGroup(settingsButton);

    playSoloButton = new Button("Solo", middle, heightButton +5, widthButton, heightButton);
    playSoloButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    playSoloButton->setTexture(":/textures/broken_button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    playSoloButton->setCornerRadius(15);
    addToGroup(playSoloButton);

    playMultiButton = new Button("Multiplayer", middle, (heightButton + 5) * 2, widthButton, heightButton);
    playMultiButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    playMultiButton->setTexture(":/textures/button.png", ":/textures/button.png", ":/textures/button_pressed.png");
    playMultiButton->setCornerRadius(15);
    addToGroup(playMultiButton);

    aboutButton = new Button("About", middle, (heightButton + 5) * 3, widthButton, heightButton);
    aboutButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    aboutButton->setTexture(":/textures/broken_button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    aboutButton->setCornerRadius(15);
    addToGroup(aboutButton);

    exitButton = new Button("Quit", middle, (heightButton + 5) * 4, widthButton, heightButton);
    exitButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    exitButton->setTexture(":/textures/button.png", ":/textures/button.png", ":/textures/button_pressed.png");
    exitButton->setCornerRadius(15);
    addToGroup(exitButton);

    QObject::connect(playSoloButton, &Button::clicked, []() {
        qDebug() << "Lancer le jeu en Solo";
        Widget::sceneData.soundManager->playSound("water");
        Widget::sceneData.menuManager->switchMenu("SoloSettingsMenu");
    });

    QObject::connect(playMultiButton, &Button::clicked, []() {
        qDebug() << "Lancer le jeu en Multi";
        Widget::sceneData.menuManager->switchMenu("MultiSettingsMenu");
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

void MainMenu::resize() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 4;
    int offset = 30;

    background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    playSoloButton->setButtonPos(middle, heightButton +5);
    playSoloButton->setButtonSize(widthButton, heightButton);

    playMultiButton->setButtonPos(middle, (heightButton + 5) * 2);
    playMultiButton->setButtonSize(widthButton, heightButton);

    aboutButton->setButtonPos(middle, (heightButton + 5) * 3);
    aboutButton->setButtonSize(widthButton, heightButton);

    exitButton->setButtonPos(middle, (heightButton + 5) * 4);
    exitButton->setButtonSize(widthButton, heightButton);
}

