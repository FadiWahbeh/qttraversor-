#ifndef LANGUAGESETTINGSMENU_H
#define LANGUAGESETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class LanguageSettingsMenu : public Menu {
public:
    explicit LanguageSettingsMenu();
    void setup() override;
    void resize() override;

    Panel *background;
    Panel *backgroundMenu;

    Text *voiceText;
    Text *subTittleText;

    Button *backButton;
};
#endif // LANGUAGESETTINGSMENU_H
