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

void MenuManager::resizeMenu()
{
    qDebug() << "Nombre de menus:" << menus.size();

    for (auto it = menus.begin(); it != menus.end(); ++it) {
        qDebug() << "Vérification du menu:" << it.key();

        if (!it.value()) {  // Vérifie si le pointeur est nul
            qWarning() << "Menu invalide (nullptr) détecté pour:" << it.key();
            continue;
        }

        it.value()->resize();  // Appel de la méthode resize() de Menu
    }
}
