#ifndef SOUNDSETTINGSMENU_H
#define SOUNDSETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/TextInput.h"
#include "Engine/Widgets/Slider.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class MenuManager;

class SoundSettingsMenu : public Menu {
public:
    explicit SoundSettingsMenu(QGraphicsScene *scene, MenuManager *menuManager);
    void setup() override;

    Panel *background;
    Panel *backgroundMenu;

    Text *gameSoundText;
    Text *musicText;
    Text *soundEffectText;

    Button *gameSoundButton;
    Button *musicButton;
    Button *soundEffectButton;
    Button *backButton;

    Slider *gameSoundSlider;
    Text *gameSoundValue;
    Slider *musicSlider;
    Text *musicValue;
    Slider *soundEffectSlider;
    Text *soundEffectValue;
};
#endif // SOUNDSETTINGSMENU_H
