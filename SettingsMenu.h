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
    Panel *background;
    Text *title;
    Text *volumeLabel;
    Slider *volumeSlider;
    Text *nameLabel;
    TextInput *nameInput;
    Button *backButton;

    Button *soundButton;
    Button *displayButton;
    Button *languageButton;
    Button *controlButton;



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
