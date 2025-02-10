#include "SoloSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

SoloSettingsMenu::SoloSettingsMenu() : Menu() {
    setup();
}

void SoloSettingsMenu::setup() {
    int widthButton = Widget::sceneData.width/3;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    addToGroup(background);

    int nbButtons = 3;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2; // Widget::sceneData.height * 4/6 + heightButton/2 + offset
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    backgroundMenu = new Panel(middle - offset/2, backgroudMenuY, widthButton + offset, backgroudMenuHeight);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    newGameButton = new Button("New Game", middle, backgroudMenuY + offset, widthButton, heightButton);
    newGameButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    newGameButton->setTexture(":/textures/broken_button.png", ":/textures/water.png", ":/textures/broken_button_pressed.png");
    newGameButton->setCornerRadius(15);
    addToGroup(newGameButton);

    loadSaveButton = new Button("Load Save", middle, backgroudMenuY + offset + heightButton + offset/2, widthButton, heightButton);
    loadSaveButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    loadSaveButton->setTexture(":/textures/broken_button.png", ":/textures/water.png", ":/textures/broken_button_pressed.png");
    loadSaveButton->setCornerRadius(15);
    addToGroup(loadSaveButton);

    backButton = new Button("Back", middle, backgroudMenuY + offset + heightButton * 2 + offset, widthButton, heightButton);
    backButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    backButton->setTexture(":/textures/button.png", ":/textures/button.png", ":/textures/button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    /*
    difficultyPanel = new Panel(middle, (heightButton + 5) * 2, widthButton, heightButton);
    difficultyPanel->setTexture(":/textures/gris_clair.png");
    difficultyPanel->setCornerRadius(15);
    addToGroup(difficultyPanel);

    mapLevelPanel = new Panel(middle, (heightButton + 5) * 3 , widthButton, heightButton);
    mapLevelPanel->setTexture(":/textures/gris_clair.png");
    mapLevelPanel->setCornerRadius(15);
    addToGroup(mapLevelPanel);

    difficultyText = new Text("Difficulty", middle + 5, (heightButton + 5) * 2 + heightButton / 3, 16);
    addToGroup(difficultyText);

    mapLevelText = new Text("Map/Level", middle + 5, (heightButton + 5) * 3 + heightButton / 3, 16);
    addToGroup(mapLevelText);*/

    QObject::connect(newGameButton, &Button::clicked, []() {
        qDebug() << "Lancement du jeu...";
        Widget::sceneData.menuManager->switchMenu("GameMenu");
    });

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void SoloSettingsMenu::resize()
{
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 3;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    newGameButton->setButtonPos(middle, backgroudMenuY + offset);
    newGameButton->setButtonSize(widthButton, heightButton);

    loadSaveButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2);
    loadSaveButton->setButtonSize(widthButton, heightButton);


    backButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2);
    backButton->setButtonSize(widthButton, heightButton);
}
