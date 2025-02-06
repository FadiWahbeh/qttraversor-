#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include "Menu.h"

#include "Button.h"
#include "TextInput.h"
#include "Slider.h"
#include "Text.h"
#include "Panel.h"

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
    Text *volumeLabel;
    Slider *volumeSlider;
    Text *nameLabel;
    TextInput *nameInput;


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
