#include "InGameLoadMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

InGameLoadMenu::InGameLoadMenu() : Menu() {
    setup();
}

void InGameLoadMenu::setup() {
    firstSaveButton = new Button("Save 1", 0, 0, 200,200);
    firstSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    firstSaveButton->setCornerRadius(15);


    secondSaveButton = new Button("Save 2", 0, 0, 200, 200);
    secondSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    secondSaveButton->setCornerRadius(15);


    thirdSaveButton = new Button("Save 3", 0, 0, 200, 200);
    thirdSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    thirdSaveButton->setCornerRadius(15);


    forthSaveButton = new Button("Save 4", 0, 0, 200, 200);
    forthSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    forthSaveButton->setCornerRadius(15);


    backButton = new Button("Back", 0, 0, 200, 200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);


    addItem(firstSaveButton,0,0);
    addItem(secondSaveButton,1,0);
    addItem(thirdSaveButton,2,0);
    addItem(forthSaveButton,3,0);
    addItem(backButton,4,0);

    QObject::connect(firstSaveButton, &Button::clicked, []() {
    });

    QObject::connect(secondSaveButton, &Button::clicked, []() {
    });

    QObject::connect(thirdSaveButton, &Button::clicked, []() {
    });

    QObject::connect(forthSaveButton, &Button::clicked, []() {
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->enableOverlay("PauseMenu");
    });
}

void InGameLoadMenu::resize()
{
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    /*backgroundMenu->setPanelPos(viewX + middle - offset/2, viewY + backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    firstSaveButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + offset/2);
    firstSaveButton->setButtonSize(widthButton, heightButton);

    secondSaveButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton + offset * 1);
    secondSaveButton->setButtonSize(widthButton, heightButton);

    thirdSaveButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton * 2 + offset * 1.5);
    thirdSaveButton->setButtonSize(widthButton, heightButton);

    forthSaveButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton * 3 + offset * 2);
    forthSaveButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton * 4 + offset * 2.5);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void InGameLoadMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        firstSaveButton->setText("Save 1");
        secondSaveButton->setText("Save 2");
        thirdSaveButton->setText("Save 3");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        firstSaveButton->setText("Sauvegarde 1");
        secondSaveButton->setText("Sauvegarde 2");
        thirdSaveButton->setText("Sauvegarde 3");
        backButton->setText("Retour");
    }
}
