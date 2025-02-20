#include "InGameControlSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

InGameControlSettingsMenu::InGameControlSettingsMenu() : Menu() {
    setup();
}

void InGameControlSettingsMenu::setup() {

    upButton = new Text("Up", 0, 0, 20);

    upButtonValue = new Button("Z", 0, 0, 200, 200);
    upButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    upButtonValue->setCornerRadius(15);

    downButton = new Text("Down", 0, 0, 200);

    downButtonValue = new Button("S", 0, 0, 200, 200 );
    downButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    downButtonValue->setCornerRadius(15);

    leftButton = new Text("Left", 0, 0, 20);

    leftButtonValue = new Button("Q", 0, 0, 200, 200);
    leftButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    leftButtonValue->setCornerRadius(15);


    rightButton = new Text("Right", 0, 0, 20);
    addToGroup(rightButton);

    rightButtonValue = new Button("D", 0, 0, 200, 200);
    rightButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    rightButtonValue->setCornerRadius(15);


    backButton = new Button("Retour", 0, 0, 200, 200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);


    addToGroup(upButton);
    addItem(upButtonValue,0,0);
    addItem(downButton,1,0);
    addItem(downButtonValue,2,0);
    addItem(leftButton,3,0);
    addItem(leftButtonValue,4,0);
    addItem(rightButtonValue,5,0);


    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameSettingsMenu");
    });
}

void InGameControlSettingsMenu::resize() {

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    /*backgroundMenu->setPanelPos(viewX + middle - offset / 2, viewY + backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    // Set positions for text elements
    upButton->setTextPos(viewX + middle, viewY + backgroudMenuY + offset);
    upButton->setFontSize(widthButton / 14);

    downButton->setTextPos(viewX + middle, viewY + backgroudMenuY + offset + heightButton + offset / 2);
    downButton->setFontSize(widthButton / 14);

    leftButton->setTextPos(viewX + middle, viewY + backgroudMenuY + offset + (heightButton + offset / 2) * 2);
    leftButton->setFontSize(widthButton / 14);

    rightButton->setTextPos(viewX + middle, viewY + backgroudMenuY + offset + (heightButton + offset / 2) * 3);
    rightButton->setFontSize(widthButton / 14);

    // Set positions for button elements
    upButtonValue->setButtonPos(viewX + middle + widthButton / 2, viewY + backgroudMenuY + offset);
    upButtonValue->setButtonSize(widthButton / 2, heightButton / 2 - 3);

    downButtonValue->setButtonPos(viewX + middle + widthButton / 2, viewY + backgroudMenuY + offset + heightButton + offset / 2);
    downButtonValue->setButtonSize(widthButton / 2, heightButton / 2 - 3);

    leftButtonValue->setButtonPos(viewX + middle + widthButton / 2, viewY + backgroudMenuY + offset + (heightButton + offset / 2) * 2);
    leftButtonValue->setButtonSize(widthButton / 2, heightButton / 2 - 3);

    rightButtonValue->setButtonPos(viewX + middle + widthButton / 2, viewY + backgroudMenuY + offset + (heightButton + offset / 2) * 3);
    rightButtonValue->setButtonSize(widthButton / 2, heightButton / 2 - 3);

    backButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + offset + (heightButton + offset / 2) * 4);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void InGameControlSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {

    }
    else if(Widget::sceneData.language == "FR")
    {

    }
}
