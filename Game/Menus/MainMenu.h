#ifndef MAINMENU_H
#define MAINMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/TextInput.h"
#include "Engine/Widgets/Slider.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/DropdownMenu.h"
#include "Engine/Widgets/Checkbox.h"
#include "Engine/Widgets/MultiChoiceButton.h"

class MenuManager;

class MainMenu : public Menu {

public:
    explicit MainMenu(QGraphicsScene *scene, MenuManager *menuManager);
    virtual ~MainMenu();

    void setup() override;

private:
    Button *settingsButton;

    Button *playSoloButton;
    Button *playMultiButton;
    Button *aboutButton;
    Button *exitButton;

    Panel *background;
};

#endif // MAINMENU_H
