#include "InGameDisplaySettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

InGameDisplaySettingsMenu::InGameDisplaySettingsMenu() : Menu() {
    setup();

}

void InGameDisplaySettingsMenu::setup() {
    fullscreenText = new Text("Fullscreen", 0, 0, 20);


    fullscreenCheckbox = new Checkbox(0, 0, 200, 200);
    fullscreenCheckbox->setTexture(":/textures/checkbox_blue.png", ":/textures/checkbox_blue_crossed.png");
    fullscreenCheckbox->setCheckbox(Widget::sceneData.settings->value("application/fullscreen", false).toBool());

    resolutionText = new Text("Resolution", 0, 0, 20);

    QStringList resolutionOptions = { "720x480", "1280x720", "1920x1080", "2560x1440" };
    resolutionChoiceButton = new MultiChoiceButton(0, 0, 200, 200, resolutionOptions);
    resolutionChoiceButton->setTexture(":/textures/button.png", ":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    resolutionChoiceButton->setOption(Widget::sceneData.settings->value("application/resolution", "720x480").toString());

    applyButton = new Button("Apply", middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2, widthButton, heightButton);
    applyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/button_pressed.png");
    applyButton->setCornerRadius(15);

    backButton = new Button("Back", middle, backgroudMenuY + heightButton * 3 + offset * 2, widthButton, heightButton);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addItem(fullscreenText,0,0);
    addItem(fullscreenCheckbox,1,0);
    addItem(resolutionText,2,0);
    addItem(resolutionChoiceButton,3,0);
    addItem(applyButton,4,0);
    addItem(backButton,5,0);

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->enableOverlay("InGameSettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, [this]() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::setResolution(fullscreenCheckbox->isChecked(), resolutionChoiceButton->getCurrentOption());
        Widget::sceneData.scene->setSceneRect( Widget::sceneData.game->getCurrentMap()->boundingRect());
    });
}

void InGameDisplaySettingsMenu::resize() {
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);
}

void InGameDisplaySettingsMenu::changeLanguage(){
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
