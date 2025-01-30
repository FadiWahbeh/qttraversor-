#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include "Menu.h"

class MenuManager;

class SettingsMenu : public Menu {
public:
    explicit SettingsMenu(QGraphicsScene *scene, MenuManager *menuManager);
    void setup() override;

private:
    Button *backButton;
};

#endif // SETTINGSMENU_H
