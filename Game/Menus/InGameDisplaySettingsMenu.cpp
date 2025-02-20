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


    resolutionText = new Text("Resolution", 0, 0, 20);


    QStringList resolutionOptions = { "720x480", "1280x720", "1920x1080", "2560x1440" };
    resolutionChoiceButton = new MultiChoiceButton(0, 0, 200, 200, resolutionOptions);
    resolutionChoiceButton->setTexture(":/textures/button.png", ":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");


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
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameSettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, [this]() {
        qDebug() << "Application des paramètres";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::setResolution(fullscreenCheckbox->isChecked(), resolutionChoiceButton->getCurrentOption());
        Widget::sceneData.scene->setSceneRect( Widget::sceneData.game->getCurrentMap()->boundingRect());
    });
}

void InGameDisplaySettingsMenu::resize() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 5;
    int offset = 30;
    int backgroudMenuHeight = offset/2 + (heightButton + offset/2) * nbButtons;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    int viewX = -Widget::sceneData.view->viewportTransform().dx();
    int viewY = -Widget::sceneData.view->viewportTransform().dy();

    /*backgroundMenu->setPanelPos(viewX + middle - offset/2, viewY + backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    fullscreenText->setTextPos(viewX + middle, viewY + backgroudMenuY + offset);
    fullscreenText->setFontSize(widthButton / 14);

    fullscreenCheckbox->setCheckboxPos(viewX + middle + widthButton / 2, viewY + backgroudMenuY + offset);
    fullscreenCheckbox->setCheckboxSize(heightButton / 2.5, heightButton / 2.5);

    resolutionText->setTextPos(viewX + middle, viewY + backgroudMenuY + offset + heightButton + offset);
    resolutionText->setFontSize(widthButton / 14);

    resolutionChoiceButton->setMultiChoiceButtonPos(viewX + middle + widthButton / 2, viewY + backgroudMenuY + offset + heightButton + offset);
    resolutionChoiceButton->setMultiChoiceButtonSize(widthButton / 2, heightButton / 2);

    applyButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + offset + (heightButton + offset) * 2);
    applyButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + offset + (heightButton + offset) * 3);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void InGameDisplaySettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {

    }
    else if(Widget::sceneData.language == "FR")
    {

    }
}
