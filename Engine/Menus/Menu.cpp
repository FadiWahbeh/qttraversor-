#include "Menu.h"

#include "MenuManager.h"

Menu::Menu(QGraphicsScene *scene, MenuManager *menuManager) : scene(scene), menuManager(menuManager) {
    //scene->addItem(this);
    setHandlesChildEvents(false);
}

Menu::~Menu() {
    clear();
}

void Menu::clear() {
    for (QGraphicsItem *item : childItems()) {
        scene->removeItem(item);
        delete item;
    }
}
