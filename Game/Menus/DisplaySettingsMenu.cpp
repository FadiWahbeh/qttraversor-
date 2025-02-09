#include "DisplaySettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

DisplaySettingsMenu::DisplaySettingsMenu() : Menu() {
    setup();
}

void DisplaySettingsMenu::setup() {
    int widthButton = Widget::sceneData.width/3;
    int heightButton = Widget::sceneData.height/7 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/nuage.png");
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
    addToGroup(fullscreenCheckbox);

    resolutionText = new Text("Resolution", middle, backgroudMenuY + offset + heightButton + offset/2, 16);
    addToGroup(resolutionText);

    QStringList resolutionOptions = { "720x480", "1280x720", "1920x1080" };
    resolutionChoiceButton = new MultiChoiceButton(middle * 1.5, backgroudMenuY + offset + heightButton + offset/2, widthButton/2, heightButton/2, resolutionOptions);
    resolutionChoiceButton->setTexture(":/textures/button.png", ":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    addToGroup(resolutionChoiceButton);

    applyButton = new Button("Apply", middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2, widthButton, heightButton);
    applyButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    applyButton->setTexture(":/textures/button.png", ":/textures/button.png", ":/textures/button_pressed.png");
    applyButton->setCornerRadius(15);
    addToGroup(applyButton);

    backButton = new Button("Back", middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2 + heightButton + offset/2, widthButton, heightButton);
    backButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    backButton->setTexture(":/textures/button.png", ":/textures/button.png", ":/textures/button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, [this]() {
        qDebug() << "Application des paramètres";
        Widget::setResolution(fullscreenCheckbox->isChecked(), resolutionChoiceButton->getCurrentOption());
    });
}


