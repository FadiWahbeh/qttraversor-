#ifndef MAINMENU_H
#define MAINMENU_H

#include "Menu.h"

#include "Button.h"
#include "TextInput.h"
#include "Slider.h"
#include "Text.h"
#include "Panel.h"
#include "DropdownMenu.h"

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

    TextInput *inputField;

    Slider *slider;

    Text *title;

    Panel *panel;
};

#endif // MAINMENU_H
