#include "TutoMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

QString language = "fr_FR";

TutoMenu::TutoMenu() : Menu() {
    setup();
}

void TutoMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    if (language == "fr_FR")
    {
        background->setTexture(":/Tuto/tuto_fr_FR.png");
    }
    else {
        background->setTexture(":/Tuto/tuto_eng_ENG.png");
    }
    addToGroup(background);

    backButton = new Button("", 10, 10, 60, 60);
    backButton->setTexture(":/textures/checkbox_blue_crossed.png", ":/textures/checkbox_blue_crossed.png", ":/textures/checkbox_blue_crossed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void TutoMenu::resize()
{
    background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);
}
