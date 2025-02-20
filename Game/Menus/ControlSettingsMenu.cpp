#include "ControlSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

ControlSettingsMenu::ControlSettingsMenu() : Menu() {
    setup();
}

void ControlSettingsMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 4;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    addToGroup(background);

    backgroundMenu = new Panel(middle - offset/2, backgroudMenuY, widthButton + offset, backgroudMenuHeight);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    upButton = new Text("Up", middle, backgroudMenuY + offset, widthButton / 14);
    addToGroup(upButton);

    upButtonValue = new Button("Z", middle + widthButton/2, backgroudMenuY + offset, widthButton/2, heightButton/2 - 3);
    upButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    upButtonValue->setCornerRadius(15);
    addToGroup(upButtonValue);

    downButton = new Text("Down", middle + 5 + widthButton/4, 4 * heightButton / 2 - 5, widthButton / 14);
    addToGroup(downButton);

    downButtonValue = new Button("S", middle + 5 + widthButton*1.25, 4 * heightButton / 2 - 5, widthButton/2, heightButton/2 - 3 );
    downButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    downButtonValue->setCornerRadius(15);
    addToGroup(downButtonValue);

    leftButton = new Text("Left", middle + 5 + widthButton/4, 5 * heightButton / 2 - 5, widthButton / 14);
    addToGroup(leftButton);

    leftButtonValue = new Button("Q",  middle + 5 + widthButton*1.25, 5 * heightButton / 2 - 5, widthButton/2, heightButton/2 - 3);
    leftButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    leftButtonValue->setCornerRadius(15);
    addToGroup(leftButtonValue);

    rightButton = new Text("Right", middle + 5 + widthButton/4, 6 * heightButton / 2 - 5, widthButton / 14);
    addToGroup(rightButton);

    rightButtonValue = new Button("D", middle + 5 + widthButton*1.25, 6 * heightButton / 2 - 5, widthButton/2, heightButton/2 - 3);
    rightButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    rightButtonValue->setCornerRadius(15);
    addToGroup(rightButtonValue);

    backButton = new Button("Retour", middle + widthButton/2, (heightButton + 5) * 4 + heightButton/4, widthButton, heightButton/2);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });
}

void ControlSettingsMenu::resize() {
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

    upButton->setTextPos(middle, backgroudMenuY + offset);
    upButton->setFontSize(widthButton / 14);

    upButtonValue->setButtonPos(middle + widthButton/2, backgroudMenuY + offset);
    upButtonValue->setButtonSize(widthButton/2, heightButton/2 - 3);

    downButton->setTextPos(middle, backgroudMenuY * 2 + offset);
    downButton->setFontSize(widthButton / 14);

    downButtonValue->setButtonPos(middle + widthButton/2, backgroudMenuY * 2 + offset);
    downButtonValue->setButtonSize(widthButton/2, heightButton/2 - 3);

    leftButton->setTextPos(middle, backgroudMenuY * 3 + offset);
    leftButton->setFontSize(widthButton / 14);

    leftButtonValue->setButtonPos(middle + widthButton/2, backgroudMenuY * 3 + offset);
    leftButtonValue->setButtonSize(widthButton/2, heightButton/2 - 3);

    rightButton->setTextPos(middle, backgroudMenuY * 4 + offset);
    rightButton->setFontSize(widthButton / 14);

    rightButtonValue->setButtonPos(middle + widthButton/2, backgroudMenuY * 4 + offset);
    rightButtonValue->setButtonSize(widthButton/2, heightButton/2 - 3);

    backButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2 + heightButton + offset/2);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void ControlSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        upButton->setText("Up");
        downButton->setText("Down");
        leftButton->setText("Left");
        rightButton->setText("Right");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        upButton->setText("Haut");
        downButton->setText("Bas");
        leftButton->setText("Gauche");
        rightButton->setText("Droite");
        backButton->setText("Retour");
    }
}
