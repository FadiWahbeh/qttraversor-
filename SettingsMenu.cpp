#include "SettingsMenu.h"

#include "MenuManager.h"

#include "widget.h"

SettingsMenu::SettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

void SettingsMenu::setup() {
    backButton = new Button("Retour");
    backButton->setPos(200, 150);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";

        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}
