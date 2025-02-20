#include "DisplaySettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

DisplaySettingsMenu::DisplaySettingsMenu() : Menu() {
    setup();

}

void DisplaySettingsMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    background->setCornerRadius(0);
    addToGroup(background);

    int nbButtons = 4;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    backgroundMenu = new Panel(middle - offset/2, backgroudMenuY, widthButton + offset, backgroudMenuHeight);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    fullscreenText = new Text("Fullscreen", middle, backgroudMenuY + offset, 16);
    addToGroup(fullscreenText);

    fullscreenCheckbox = new Checkbox(middle * 1.5, backgroudMenuY + offset, heightButton/2.5, heightButton/2.5);
    fullscreenCheckbox->setTexture(":/textures/checkbox_blue.png", ":/textures/checkbox_blue_crossed.png");
    fullscreenCheckbox->setCheckbox(Widget::sceneData.settings->value("application/fullscreen", false).toBool());
    addToGroup(fullscreenCheckbox);

    resolutionText = new Text("Resolution", middle, backgroudMenuY + offset + heightButton + offset/2, 16);
    addToGroup(resolutionText);

    QStringList resolutionOptions = { "720x480", "1280x720", "1920x1080", "2560x1440" };
    resolutionChoiceButton = new MultiChoiceButton(middle * 1.5, backgroudMenuY + offset + heightButton + offset/2, widthButton/2, heightButton/2, resolutionOptions);
    resolutionChoiceButton->setTexture(":/textures/button.png", ":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    resolutionChoiceButton->setOption(Widget::sceneData.settings->value("application/resolution", "720x480").toString());
    addToGroup(resolutionChoiceButton);

    applyButton = new Button("Apply", middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2, widthButton, heightButton);
    applyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/button_pressed.png");
    applyButton->setCornerRadius(15);
    addToGroup(applyButton);

    backButton = new Button("Back", middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2 + heightButton + offset/2, widthButton, heightButton);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, [this]() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::setResolution(fullscreenCheckbox->isChecked(), resolutionChoiceButton->getCurrentOption());
    });
}

void DisplaySettingsMenu::resize() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 4;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    /*background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    fullscreenText->setTextPos(middle, backgroudMenuY + offset);
    fullscreenText->setFontSize(widthButton / 14);

    fullscreenCheckbox->setCheckboxPos(middle * 1.5, backgroudMenuY + offset);
    fullscreenCheckbox->setCheckboxSize(heightButton/2.5, heightButton/2.5);

    resolutionText->setTextPos(middle, backgroudMenuY + offset + heightButton + offset/2);
    resolutionText->setFontSize(widthButton / 14);

    resolutionChoiceButton->setMultiChoiceButtonPos(middle * 1.32, backgroudMenuY + offset + heightButton + offset/2);
    resolutionChoiceButton->setMultiChoiceButtonSize(widthButton/2, heightButton/2);

    applyButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2);
    applyButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2 + heightButton + offset/2);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void DisplaySettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        fullscreenText->setText("Fullscreen");
        resolutionText->setText("Resolution");
        applyButton->setText("Apply");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        fullscreenText->setText("Plein écran");
        resolutionText->setText("Résolution");
        applyButton->setText("Appliquer");
        backButton->setText("Retour");
    }
}
