#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/TextInput.h"
#include "Engine/Widgets/Slider.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class MenuManager;

class SettingsMenu : public Menu {
public:
    explicit SettingsMenu(QGraphicsScene *scene, MenuManager *menuManager);
    void setup() override;

private:
    Button *settingButton;

    Button *soundButton;
    Button *displayButton;
    Button *controlButton;
    Button *languageButton;

    Button *backButton;

    Panel *background;

    Button *fullScreenButton;
    Button *boarderScreenButton;
    Button *colorButton;

    Button *upButton;
    Button *downButton;
    Button *leftButton;
    Button *rightButton;

    Button *voiceButton;
    Button *subtitleButton;

};

#endif // SETTINGSMENU_H
