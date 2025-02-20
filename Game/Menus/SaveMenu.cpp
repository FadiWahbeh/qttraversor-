#include "SaveMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

SaveMenu::SaveMenu() : Menu() {
    setup();
}

void SaveMenu::setup() {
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

    firstSaveButton = new Button("Save 1", middle, backgroudMenuY + offset, widthButton, heightButton);
    firstSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    firstSaveButton->setCornerRadius(15);
    addToGroup(firstSaveButton);

    secondSaveButton = new Button("Save 2", middle, backgroudMenuY + offset + heightButton + offset/2, widthButton, heightButton);
    secondSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    secondSaveButton->setCornerRadius(15);
    addToGroup(secondSaveButton);

    thirdSaveButton = new Button("Save 3", middle, backgroudMenuY + offset + 2 * (heightButton + offset/2), widthButton, heightButton);
    thirdSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    thirdSaveButton->setCornerRadius(15);
    addToGroup(thirdSaveButton);

    backButton = new Button("Back", middle, backgroudMenuY + offset + 3 * (heightButton + offset/2), widthButton, heightButton);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(firstSaveButton, &Button::clicked, []() {
        qDebug() << "Sauvegarde dans la save n°1";
    });

    QObject::connect(secondSaveButton, &Button::clicked, []() {
        qDebug() << "Sauvegarde dans la save n°2";
    });

    QObject::connect(thirdSaveButton, &Button::clicked, []() {
        qDebug() << "Sauvegarde dans la save n°3";
    });

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("PauseMenu");
    });
}

void SaveMenu::resize()
{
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

    firstSaveButton->setButtonPos(middle, backgroudMenuY + offset);
    firstSaveButton->setButtonSize(widthButton, heightButton);

    secondSaveButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2);
    secondSaveButton->setButtonSize(widthButton, heightButton);

    thirdSaveButton->setButtonPos(middle, backgroudMenuY + offset + 2 * (heightButton + offset/2));
    thirdSaveButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(middle, backgroudMenuY + offset + 3 * (heightButton + offset/2));
    backButton->setButtonSize(widthButton, heightButton);*/
}

void SaveMenu::changeLanguage(){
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
};
