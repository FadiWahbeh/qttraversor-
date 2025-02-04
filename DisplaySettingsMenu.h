#ifndef DISPLAYSETTINGSMENU_H
#define DISPLAYSETTINGSMENU_H

#include "Menu.h"

#include "Button.h"
#include "Slider.h"
#include "Text.h"
#include "Panel.h"

class MenuManager;

class DisplaySettingsMenu : public Menu {
public:
    explicit DisplaySettingsMenu(QGraphicsScene *scene, MenuManager *menuManager);
    void setup() override;

    Button *fullScreenButton;

    Button *borderScreenButton;

    Button *backButton;
};
#endif // DISPLAYSETTINGSMENU_H
