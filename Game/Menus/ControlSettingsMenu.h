#ifndef CONTROLSETTINGSMENU_H
#define CONTROLSETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class MenuManager;

class ControlSettingsMenu : public Menu {
public:
    explicit ControlSettingsMenu(QGraphicsScene *scene, MenuManager *menuManager);
    void setup() override;

    Panel *background;
    Panel *backgroundMenu;

    Button *UpButton;
    Button *DownButton;
    Button *LeftButton;
    Button *RightButton;

    Text *UpButtonValue;
    Text *DownButtonValue;
    Text *LeftButtonValue;
    Text *RightButtonValue;

    Button *backButton;
};
#endif // CONTROLSETTINGSMENU_H
