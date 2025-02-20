#ifndef PAUSEMENU_H
#define PAUSEMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Checkbox.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/MultiChoiceButton.h"

class PauseMenu : public Menu {
public:
    explicit PauseMenu();
    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *backgroundMenu;

    Button *saveButton;
    Button *loadSaveButton;
    Button *settingsButton;
    Button *backButton;
    Button *mainMenuButton;
};

#endif // PAUSEMENU_H
