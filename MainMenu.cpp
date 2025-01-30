#include "MainMenu.h"

#include "MenuManager.h"

#include "widget.h"

#include <QApplication>

MainMenu::MainMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

MainMenu::~MainMenu() {

}

void MainMenu::setup() {
    panel = new Panel(50, 50, 200, 100, Qt::blue);
    panel->setColor(Qt::red);
    panel->setTexture(":/textures/water.png");
    addToGroup(panel);

    title = new Text("Bienvenue", 100, 50, 24);
    addToGroup(title);

    playButton = new Button("Jouer", 200, 150, 100, 50);
    playButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    addToGroup(playButton);

    settingsButton = new Button("Paramètres", 200, 250, 100, 50);
    settingsButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    addToGroup(settingsButton);

    exitButton = new Button("Quitter", 200, 350, 100, 50);
    exitButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    addToGroup(exitButton);

    inputField = new TextInput(450, 250, 200, 50);
    addToGroup(inputField);

    slider = new Slider(450, 200, 200, 20);
    addToGroup(slider);

    QObject::connect(slider, &Slider::valueChanged, [](qreal value) {
        qDebug() << "Valeur du slider :" << value;
    });

    // Connexions des boutons
    QObject::connect(playButton, &Button::clicked, []() {
        qDebug() << "Lancer le jeu";
    });

    QObject::connect(settingsButton, &Button::clicked, []() {
        qDebug() << "Ouvrir les paramètres";

        Widget::sceneData.menuManager->switchMenu("Settings");
    });

    QObject::connect(exitButton, &Button::clicked, []() {
        qDebug() << "Quitter le jeu";

        QApplication::quit();
    });
}
