#include "InGameLanguageSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

InGameLanguageSettingsMenu::InGameLanguageSettingsMenu() : Menu() {
    setup();
}

void InGameLanguageSettingsMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 4;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    backgroundMenu = new Panel(middle - offset/2, backgroudMenuY, widthButton + offset, backgroudMenuHeight);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    QStringList voiceChoiceOption = { "ENG", "FR" };

    languageText = new Text("Language", middle, backgroudMenuY + offset + heightButton + offset/2, 16);
    addToGroup(languageText);

    QStringList subTittleChoiceOption = { "ENG","FR" };

    languageMultiChoice = new MultiChoiceButton(middle + widthButton/2, backgroudMenuY + offset + heightButton + offset/2, widthButton * 1/2, heightButton * 1/2, subTittleChoiceOption);
    languageMultiChoice->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    addToGroup(languageMultiChoice);

    applyButton = new Button("Apply", middle, backgroudMenuY + offset + 2 * (heightButton + offset/2), widthButton, heightButton/2);
    applyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    applyButton->setCornerRadius(15);
    addToGroup(applyButton);

    backButton = new Button("Back", middle, backgroudMenuY + offset + 3 * (heightButton + offset/2), widthButton, heightButton/2);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameSettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, [this]() {
        qDebug() << "Application des paramètres";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.soundManager->playSound("level");
    });
}

void InGameLanguageSettingsMenu::resize()
{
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

    languageText->setTextPos(viewX + middle, viewY + backgroudMenuY + offset);
    languageText->setFontSize(widthButton / 14);

    languageMultiChoice->setMultiChoiceButtonPos(viewX + middle + widthButton / 2, viewY + backgroudMenuY + offset);
    languageMultiChoice->setMultiChoiceButtonSize(widthButton / 2, heightButton / 2);

    applyButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + offset + heightButton + offset);
    applyButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + offset + (heightButton + offset) * 2);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void InGameLanguageSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        languageText->setText("Language");
        applyButton->setText("Apply");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        languageText->setText("Langue");
        applyButton->setText("Appliquer");
        backButton->setText("Retour");
    }
}
