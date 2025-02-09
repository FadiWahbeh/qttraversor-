#ifndef MENUMANAGER_H
#define MENUMANAGER_H

#include <QMap>
#include <QString>

#include "Menu.h"

class MenuManager {
public:
    explicit MenuManager();
    ~MenuManager();

    void addMenu(const QString &name, Menu *menu);
    void switchMenu(const QString &name);
    void resizeMenu();
private:
    QMap<QString, Menu*> menus;
    Menu *currentMenu;
};

#endif // MENUMANAGER_H
