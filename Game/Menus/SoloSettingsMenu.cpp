#include "SoloSettingsMenu.h"

#include "Engine/Menus/MenuManager.h"
#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

SoloSettingsMenu::SoloSettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

void SoloSettingsMenu::setup() {
    int widthButton = Widget::sceneData.width/2;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/nuage.png");
    addToGroup(background);

    backgroundMenu = new Panel(middle - 15, heightButton - 10, widthButton + 30 , Widget::sceneData.height * 4/6 + heightButton/2 + 30);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);


    difficultyPanel = new Panel(middle, (heightButton + 5) * 2, widthButton, heightButton);
    difficultyPanel->setTexture(":/textures/gris_clair.png");
    difficultyPanel->setCornerRadius(15);
    addToGroup(difficultyPanel);

    mapLevelPanel = new Panel(middle, (heightButton + 5) * 3 , widthButton, heightButton);
    mapLevelPanel->setTexture(":/textures/gris_clair.png");
    mapLevelPanel->setCornerRadius(15);
    addToGroup(mapLevelPanel);

    newGameButton = new Button("New Game", middle, (heightButton + 5), widthButton, heightButton);
    newGameButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    newGameButton->setTexture(":/textures/nuage_button.png", ":/textures/water.png", ":/textures/wall.png");
    newGameButton->setCornerRadius(15);
    addToGroup(newGameButton);

    difficultyText = new Text("Difficulty", middle + 5, (heightButton + 5) * 2 + heightButton / 3, 16);
    addToGroup(difficultyText);

    mapLevelText = new Text("Map/Level", middle + 5, (heightButton + 5) * 3 + heightButton / 3, 16);
    addToGroup(mapLevelText);

    loadSaveButton = new Button("Load Save", middle, (heightButton +5) * 4, widthButton, heightButton);
    loadSaveButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    loadSaveButton->setTexture(":/textures/nuage_button.png", ":/textures/water.png", ":/textures/wall.png");
    loadSaveButton->setCornerRadius(15);
    addToGroup(loadSaveButton);

    backButton = new Button("Back", middle, (heightButton + 5) * 5, widthButton, heightButton/2);
    backButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    backButton->setTexture(":/textures/nuage_button.png", ":/textures/water.png", ":/textures/wall.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(newGameButton, &Button::clicked, [this]() {
        qDebug() << "Lancement du jeu...";
    });

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}
