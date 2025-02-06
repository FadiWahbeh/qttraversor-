#ifndef SOUNDSETTINGSMENU_H
#define SOUNDSETTINGSMENU_H
#include "Menu.h"

#include "Button.h"
#include "TextInput.h"
#include "Slider.h"
#include "Text.h"
#include "Panel.h"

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
