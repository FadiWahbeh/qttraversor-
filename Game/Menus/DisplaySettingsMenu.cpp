#include "DisplaySettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

DisplaySettingsMenu::DisplaySettingsMenu() : Menu() {
    setup();
}

void DisplaySettingsMenu::setup() {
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

    //fullScreenButton = new Text("FullScreen", middle + 5, 3 * heightButton / 2 - 5, 16);
    //addToGroup(fullScreenButton);

    fullScreenCheckbox = new Checkbox(middle + widthButton * 1.7, 3 * heightButton / 2, heightButton/3, heightButton/3);
    fullScreenCheckbox->setTexture(":/textures/checkbox_blue.png", ":/textures/checkbox_blue_crossed.png");
    addToGroup(fullScreenCheckbox);

    //borderScreenButton = new Text("Border Screen", middle + 5, 5 * heightButton / 2 - 5, 16);
    //addToGroup(borderScreenButton);

    //choiceColorButton = new Text("Choice Color", middle + 5, 7 * heightButton / 2 - 5, 16);
    //addToGroup(choiceColorButton);

    backButton = new Button("Back", middle + widthButton/2, (heightButton + 5) * 4 + heightButton/4, widthButton, heightButton/2);
    backButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    backButton->setTexture(":/textures/nuage_button.png", ":/textures/water.png", ":/textures/wall.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });
}


