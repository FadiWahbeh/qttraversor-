#include "LanguageSettingsMenu.h"

#include "Engine/Menus/MenuManager.h"
#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

LanguageSettingsMenu::LanguageSettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

void LanguageSettingsMenu::setup() {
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

    voiceText = new Text("Voice", middle + 5, 3 * heightButton / 2 - 5, 16);
    addToGroup(voiceText);

    subTittleText = new Text("SubTittle", middle + 5, 5 * heightButton / 2 - 5, 16);
    addToGroup(subTittleText);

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
