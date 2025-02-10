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

    int middle = Widget::sceneData.width/2 -  widthButton;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    addToGroup(background);

    backgroundMenu = new Panel(middle, heightButton + 5, widthButton*2 , Widget::sceneData.height * 4/6);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    upButton = new Text("UpButton", middle + 5 + widthButton/4, 3 * heightButton / 2 - 5, 16);
    addToGroup(upButton);

    upButtonValue = new Button("Z", middle + 5 + widthButton*1.25, 3 * heightButton / 2 - 5, widthButton/2, heightButton/2 - 3);
    upButtonValue->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    upButtonValue->setTexture(":/textures/gris_clair.jpg", ":/textures/water.png", ":/textures/wall.png");
    upButtonValue->setCornerRadius(15);
    addToGroup(upButtonValue);

    downButton = new Text("DownButton", middle + 5 + widthButton/4, 4 * heightButton / 2 - 5, 16);
    addToGroup(downButton);

    downButtonValue = new Button("S", middle + 5 + widthButton*1.25, 4 * heightButton / 2 - 5, widthButton/2, heightButton/2 - 3 );
    downButtonValue->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    downButtonValue->setTexture(":/textures/gris_clair.jpg", ":/textures/water.png", ":/textures/wall.png");
    downButtonValue->setCornerRadius(15);
    addToGroup(downButtonValue);

    leftButton = new Text("LeftButton", middle + 5 + widthButton/4, 5 * heightButton / 2 - 5, 16);
    addToGroup(leftButton);

    leftButtonValue = new Button("Q",  middle + 5 + widthButton*1.25, 5 * heightButton / 2 - 5, widthButton/2, heightButton/2 - 3);
    leftButtonValue->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    leftButtonValue->setTexture(":/textures/gris_clair.jpg", ":/textures/water.png", ":/textures/wall.png");
    leftButtonValue->setCornerRadius(15);
    addToGroup(leftButtonValue);

    rightButton = new Text("RightButton", middle + 5 + widthButton/4, 6 * heightButton / 2 - 5, 16);
    addToGroup(rightButton);

    rightButtonValue = new Button("D", middle + 5 + widthButton*1.25, 6 * heightButton / 2 - 5, widthButton/2, heightButton/2 - 3);
    rightButtonValue->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    rightButtonValue->setTexture(":/textures/gris_clair.jpg", ":/textures/water.png", ":/textures/wall.png");
    rightButtonValue->setCornerRadius(15);
    addToGroup(rightButtonValue);

    backButton = new Button("Retour", middle + widthButton/2, (heightButton + 5) * 4 + heightButton/4, widthButton, heightButton/2);
    backButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    backButton->setTexture(":/textures/broken_button.png", ":/textures/water.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });
}

void ControlSettingsMenu::resize()
{
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 4;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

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
    backButton->setButtonSize(widthButton, heightButton);
}
