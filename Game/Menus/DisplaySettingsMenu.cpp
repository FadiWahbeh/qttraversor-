#include "DisplaySettingsMenu.h"

#include "Engine/Menus/MenuManager.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

DisplaySettingsMenu::DisplaySettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

void DisplaySettingsMenu::setup() {

    backButton = new Button("Retour", 200, 380, 150, 50);
    addToGroup(backButton);

    fullScreenButton = new Button("Fullscreen", 200, 220, 150, 50);
    addToGroup(fullScreenButton);

    borderScreenButton = new Button("Retour", 200, 260, 150, 50);
    addToGroup(borderScreenButton);

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });
}


