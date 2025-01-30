#ifndef MAINMENU_H
#define MAINMENU_H

#include "Menu.h"

class MenuManager;

class MainMenu : public Menu {

public:
    explicit MainMenu(QGraphicsScene *scene, MenuManager *menuManager);
    virtual ~MainMenu();

    void setup() override;

private:
    Button *playButton;
    Button *settingsButton;
    Button *exitButton;
};

#endif // MAINMENU_H
