#ifndef SOLOSETTINGSMENU_H
#define SOLOSETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/TextInput.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class MenuManager;

class SoloSettingsMenu : public Menu {
public:
    explicit SoloSettingsMenu(QGraphicsScene *scene, MenuManager *menuManager);
    void setup() override;

    Panel *background;
    Panel *backgroundMenu;

    Button *newGameButton;
    Text *difficultyText;
    Panel *difficultyPanel;
    Text *mapLevelText;
    Panel *mapLevelPanel;

    Button *loadSaveButton;

    Button *backButton;
};
#endif // SOLOSETTINGSMENU_H
