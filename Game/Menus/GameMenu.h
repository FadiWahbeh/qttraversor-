#ifndef GAMEMENU_H
#define GAMEMENU_H

#include "Engine/Menus/Menu.h"

#include "Game/Map.h"

class GameMenu : public Menu {

public:
    explicit GameMenu();
    virtual ~GameMenu();

    void setup() override;
    void resize() override;

private:
    Map* map;
};

#endif // GAMEMENU_H
