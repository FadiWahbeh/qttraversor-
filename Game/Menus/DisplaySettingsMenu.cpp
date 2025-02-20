#include "DisplaySettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

DisplaySettingsMenu::DisplaySettingsMenu() : Menu() {
    setup();

}

void DisplaySettingsMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    background->setCornerRadius(0);

    fullscreenText = new Text("Fullscreen", 0, 0, 20);


    fullscreenCheckbox = new Checkbox(0, 0, 200, 200);
    fullscreenCheckbox->setTexture(":/textures/checkbox_blue.png", ":/textures/checkbox_blue_crossed.png");


    resolutionText = new Text("Resolution", 0, 0, 20);


    QStringList resolutionOptions = { "720x480", "1280x720", "1920x1080", "2560x1440" };
    resolutionChoiceButton = new MultiChoiceButton(0, 0, 200, 200, resolutionOptions);
    resolutionChoiceButton->setTexture(":/textures/button.png", ":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");


    applyButton = new Button("Apply", 0, 0 , 200, 200);
    applyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/button_pressed.png");
    applyButton->setCornerRadius(15);


    backButton = new Button("Back", 0, 0, 200, 200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/button_pressed.png");
    backButton->setCornerRadius(15);


    addToGroup(background);
    addItem(fullscreenText,1,0);
    addItem(fullscreenCheckbox,2,0);
    addItem(resolutionText,3,0);
    addItem(resolutionChoiceButton,4,0);
    addItem(applyButton,5,0);
    addItem(backButton,6,0);

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, [this]() {
        qDebug() << "Application des paramètres";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::setResolution(fullscreenCheckbox->isChecked(), resolutionChoiceButton->getCurrentOption());
    });
}

void DisplaySettingsMenu::resize() {

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);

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
        resolutionText->setText("Map");
        applyButton->setText("Resolution");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        fullscreenText->setText("Pleine écran");
        resolutionText->setText("Résolution");
        applyButton->setText("Apply");
        backButton->setText("Retour");
    }
}
