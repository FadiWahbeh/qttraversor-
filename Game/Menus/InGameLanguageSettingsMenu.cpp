#include "InGameLanguageSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

InGameLanguageSettingsMenu::InGameLanguageSettingsMenu() : Menu() {
    setup();
}

void InGameLanguageSettingsMenu::setup() {
    QStringList voiceChoiceOption = { "ENG", "FR" };

    languageText = new Text("Language", 0, 0, 20);


    QStringList languageCoiceOption = { "ENG","FR" };

    languageMultiChoice = new MultiChoiceButton(0, 0, 200, 200, languageCoiceOption);
    languageMultiChoice->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");


    applyButton = new Button("Apply", 0, 0, 200, 200);
    applyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    applyButton->setCornerRadius(15);


    backButton = new Button("Back", 0, 0, 200, 200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);


    addItem(languageText,0,0);
    addItem(languageMultiChoice,1,0);
    addItem(applyButton,2,0);
    addItem(backButton,3,0);

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->enableOverlay("InGameSettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.soundManager->playSound("level");
    });
}

void InGameLanguageSettingsMenu::resize()
{
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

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
