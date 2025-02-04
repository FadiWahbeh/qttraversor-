#ifndef MENUMANAGER_H
#define MENUMANAGER_H

#include <QGraphicsScene>
#include <QMap>
#include <QString>
#include "Menu.h"
#include "MainMenu.h"
#include "SettingsMenu.h"
#include "SoundSettingsMenu.h"
#include "DisplaySettingsMenu.h"

class MenuManager {
public:
    explicit MenuManager(QGraphicsScene *scene);
    ~MenuManager();

    void addMenu(const QString &name, Menu *menu);
    void switchMenu(const QString &name);

private:
    QGraphicsScene *scene;
    QMap<QString, Menu*> menus;
    Menu *currentMenu;
};

#endif // MENUMANAGER_H
