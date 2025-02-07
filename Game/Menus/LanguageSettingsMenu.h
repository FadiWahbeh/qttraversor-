#ifndef LANGUAGESETTINGSMENU_H
#define LANGUAGESETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class MenuManager;

class LanguageSettingsMenu : public Menu {
public:
    explicit LanguageSettingsMenu(QGraphicsScene *scene, MenuManager *menuManager);
    void setup() override;

    Panel *background;
    Panel *backgroundMenu;

    Text *voiceText;
    Text *subTittleText;

    Button *backButton;
};
#endif // LANGUAGESETTINGSMENU_H
