#include "LanguageSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

LanguageSettingsMenu::LanguageSettingsMenu() : Menu() {
    setup();
}

void LanguageSettingsMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    languageText = new Text("SubTittle", 0,0,20);


    QStringList languageChoiceOption = { "ENG","FR" };

    languageMultichoiceButton = new MultiChoiceButton( 0,0,200,200, languageChoiceOption);
    languageMultichoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");


    applyButton = new Button("Apply",  0,0,200,200);
    applyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    applyButton->setCornerRadius(15);


    backButton = new Button("Back",  0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);


    addToGroup(background);

    addItem(languageText,0,0);
    addItem(languageMultichoiceButton,1,0);
    addItem(applyButton,2,0);
    addItem(backButton,3,0);

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, [this]() {
        qDebug() << "Application des paramètres";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.language = languageMultichoiceButton->getCurrentOption();
        Widget::sceneData.menuManager->changeMenuLanguage();
    });
}

void LanguageSettingsMenu::resize()
{

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    /*background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    voiceText->setTextPos(middle, backgroudMenuY + offset);
    voiceText->setFontSize(widthButton / 14);

    voiceMultichoiceButton->setMultiChoiceButtonPos(middle + widthButton/2, backgroudMenuY + offset);
    voiceMultichoiceButton->setMultiChoiceButtonSize(widthButton * 1/2, heightButton * 1/2);

    subTittleText->setTextPos(middle, backgroudMenuY + offset + heightButton + offset/2);
    subTittleText->setFontSize(widthButton / 14);

    subTittleMultichoiceButton->setMultiChoiceButtonPos(middle + widthButton/2, backgroudMenuY + offset + heightButton + offset/2);
    subTittleMultichoiceButton->setMultiChoiceButtonSize(widthButton * 1/2, heightButton * 1/2);

    applyButton->setButtonPos(middle, backgroudMenuY + offset + 2 * (heightButton + offset/2));
    applyButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(middle, backgroudMenuY + offset + 3 * (heightButton + offset/2));
    backButton->setButtonSize(widthButton, heightButton);*/
}

void LanguageSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {   
        languageText->setText("Subtittle");
        applyButton->setText("Apply");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        languageText->setText("Sous-titre");
        applyButton->setText("Appliquer");
        backButton->setText("Retour");
    }
}
