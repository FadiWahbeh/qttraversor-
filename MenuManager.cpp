#include "MenuManager.h"

MenuManager::MenuManager(QGraphicsScene *scene) : scene(scene), currentMenu(nullptr) {}

MenuManager::~MenuManager() {
    for (auto menu : menus) {
        delete menu;
    }
}

void MenuManager::addMenu(const QString &name, Menu *menu) {
    menus[name] = menu;
}

void MenuManager::switchMenu(const QString &name) {
    if (menus.contains(name)) {
        if (currentMenu) {
            currentMenu->clear();
            scene->removeItem(currentMenu);
        }

        currentMenu = menus[name];
        scene->addItem(currentMenu);
    }
}
