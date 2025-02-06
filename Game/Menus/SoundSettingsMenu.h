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

    Text *volumeLabel;
    Button *backButton;

    Button *soundButton;

    Slider *musicSlider;
    Slider *soundEffectSlider;
    Slider *gameSoundSlider;

    Text *gameSoundText;
    Text *musicText;
    Text *soundEffectText;

    Text *gameSoundValue;
    Text *musicValue;
    Text *soundEffectValue;

    Panel *panel;
};
#endif // SOUNDSETTINGSMENU_H
