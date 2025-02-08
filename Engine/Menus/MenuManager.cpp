#include "MenuManager.h"

#include "../../widget.h"

MenuManager::MenuManager() : currentMenu(nullptr) {}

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
            Widget::sceneData.scene->removeItem(currentMenu);
        }

        currentMenu = menus[name];
        Widget::sceneData.scene->addItem(currentMenu);
    }
}
