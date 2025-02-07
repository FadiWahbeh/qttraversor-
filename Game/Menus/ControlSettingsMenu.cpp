#include "ControlSettingsMenu.h"

#include "Engine/Menus/MenuManager.h"
#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

ControlSettingsMenu::ControlSettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

void ControlSettingsMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/nuage.png");
    addToGroup(background);

    backgroundMenu = new Panel(middle, heightButton + 5, widthButton*2 , Widget::sceneData.height * 4/6);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    UpButton = new Button("UpButton", middle + 5, 3 * heightButton / 2 - 5, widthButton, heightButton/2 - 3);
    UpButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    UpButton->setTexture(":/textures/gris_clair.jpg", ":/textures/water.png", ":/textures/wall.png");
    UpButton->setCornerRadius(15);
    addToGroup(UpButton);

    UpButtonValue = new Text("Z", middle + 5 + widthButton*1.5, 3 * heightButton / 2 - 5, 16);
    addToGroup(UpButtonValue);

    DownButton = new Button("DownButton", middle + 5, 4 * heightButton / 2 - 5, widthButton, heightButton/2 - 3);
    DownButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    DownButton->setTexture(":/textures/gris_clair.jpg", ":/textures/water.png", ":/textures/wall.png");
    DownButton->setCornerRadius(15);
    addToGroup(DownButton);

    DownButtonValue = new Text("S", middle + 5 + widthButton*1.5, 4 * heightButton / 2 - 5, 16);
    addToGroup(DownButtonValue);

    LeftButton = new Button("LeftButton", middle + 5, 5 * heightButton / 2 - 5, widthButton, heightButton/2 - 3);
    LeftButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    LeftButton->setTexture(":/textures/gris_clair.jpg", ":/textures/water.png", ":/textures/wall.png");
    LeftButton->setCornerRadius(15);
    addToGroup(LeftButton);

    LeftButtonValue = new Text("Q", middle + 5 + widthButton*1.5, 5 * heightButton / 2 - 5, 16);
    addToGroup(LeftButtonValue);

    RightButton = new Button("RightButton", middle + 5, 6 * heightButton / 2 - 5, widthButton, heightButton/2 - 3);
    RightButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    RightButton->setTexture(":/textures/gris_clair.jpg", ":/textures/water.png", ":/textures/wall.png");
    RightButton->setCornerRadius(15);
    addToGroup(RightButton);

    RightButtonValue = new Text("D", middle + 5 + widthButton*1.5, 6 * heightButton / 2 - 5, 16);
    addToGroup(RightButtonValue);

    backButton = new Button("Retour", middle + widthButton/2, (heightButton + 5) * 4 + heightButton/4, widthButton, heightButton/2);
    backButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    backButton->setTexture(":/textures/nuage_button.png", ":/textures/water.png", ":/textures/wall.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });
}
