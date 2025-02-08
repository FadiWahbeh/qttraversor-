#ifndef DISPLAYSETTINGSMENU_H
#define DISPLAYSETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Checkbox.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class DisplaySettingsMenu : public Menu {
public:
    explicit DisplaySettingsMenu();
    void setup() override;

    Panel *background;
    Panel *backgroundMenu;

    Text *fullScreenButton;
    Checkbox *fullScreenCheckbox;

    Text *borderScreenButton;
    Text *choiceColorButton;

    Button *backButton;
};
#endif // DISPLAYSETTINGSMENU_H
