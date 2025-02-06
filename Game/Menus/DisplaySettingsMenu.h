#ifndef DISPLAYSETTINGSMENU_H
#define DISPLAYSETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Slider.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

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
