#ifndef MULTISETTINGSMENU_H
#define MULTISETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/TextInput.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class MenuManager;

class MultiSettingsMenu : public Menu {
public:
    explicit MultiSettingsMenu(QGraphicsScene *scene, MenuManager *menuManager);
    void setup() override;

    Panel *background;
    Panel *backgroundMenu;

    Button *createPartyButton;
    Button *joinPartyButton;

    /*Panel *numberPanel;
    Panel *difficultyPanel;
    Panel *mapLevelPanel;
    
    Text *numberText;
    Text *difficultyText;
    Text *mapLevelText;*/

    Button *backButton;
};
#endif // MULTISETTINGSMENU_H
