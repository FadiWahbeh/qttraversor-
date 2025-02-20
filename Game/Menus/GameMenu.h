#ifndef GAMEMENU_H
#define GAMEMENU_H

#include "Engine/Menus/Menu.h"

//#include "Game/Game.h"

class GameMenu : public Menu {

public:
    explicit GameMenu();
    virtual ~GameMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    //Game* game;
};

#endif // GAMEMENU_H
