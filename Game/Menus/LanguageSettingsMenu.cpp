#include "LanguageSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

LanguageSettingsMenu::LanguageSettingsMenu() : Menu() {
    setup();
}

void LanguageSettingsMenu::setup() {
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

    voiceText = new Text("Voice", middle, backgroudMenuY + offset, 16);
    addToGroup(voiceText);

    QStringList voiceChoiceOption = { "ENG", "FR" };

    voiceMultichoiceButton = new MultiChoiceButton(middle + widthButton/2, backgroudMenuY + offset, widthButton * 1/2, heightButton * 1/2, voiceChoiceOption);
    voiceMultichoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    addToGroup(voiceMultichoiceButton);

    subTittleText = new Text("SubTittle", middle, backgroudMenuY + offset + heightButton + offset/2, 16);
    addToGroup(subTittleText);

    QStringList subTittleChoiceOption = { "ENG","FR" };

    subTittleMultichoiceButton = new MultiChoiceButton(middle + widthButton/2, backgroudMenuY + offset + heightButton + offset/2, widthButton * 1/2, heightButton * 1/2, subTittleChoiceOption);
    subTittleMultichoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    addToGroup(subTittleMultichoiceButton);

    applyButton = new Button("Apply", middle, backgroudMenuY + offset + 2 * (heightButton + offset/2), widthButton, heightButton/2);
    applyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    applyButton->setCornerRadius(15);
    addToGroup(applyButton);

    backButton = new Button("Back", middle, backgroudMenuY + offset + 3 * (heightButton + offset/2), widthButton, heightButton/2);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, [this]() {
        qDebug() << "Application des paramètres";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.language = subTittleMultichoiceButton->getCurrentOption();
        Widget::sceneData.menuManager->changeMenuLanguage();
    });
}

void LanguageSettingsMenu::resize()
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
        voiceText->setText("Voice");
        subTittleText->setText("Subtittle");
        applyButton->setText("Apply");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        voiceText->setText("Voix");
        subTittleText->setText("Sous-titre");
        applyButton->setText("Appliquer");
        backButton->setText("Retour");
    }
}
