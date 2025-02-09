#include "MainMenu.h"

#include "widget.h"

#include <QApplication>

MainMenu::MainMenu() : Menu() {
    setup();
}

MainMenu::~MainMenu() {

}

void MainMenu::setup() {

    //QColor transparentGrayColor(200, 200, 200, 155);

    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5; // 6 car nbButton+2

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    // Panel fond d'écran tout en haut
    // panel fond des menus au milieu
    // suite (boutons)

    // pour les boutons toujours faire le setColors et le setTextures.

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

    /*QStringList options = { "Option 1", "Option 2", "Option 3" };
    choice = new MultiChoiceButton(10, 300, 200, 40, options);
    choice->setTexture(":/textures/button.png", ":/textures/checkbox_blue_crossed.png", ":/textures/checkbox_blue_crossed.png");
    addToGroup(choice);*/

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

void MainMenu::resize()
{

}

