#include "SoundSettingsMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SoundSettingsMenu::SoundSettingsMenu() : Menu() {
    setup();
}

void SoundSettingsMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    gameSoundText = new Text("Game Sound", 0,0,20);

    musicText = new Text("Music", 0,0,20);

    soundEffectText = new Text("Sound Effect", 0,0,20);

    backButton = new Button("Back", 0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    gameSoundSlider = new Slider(0,0,200,200);

    //gameSoundValue = new Text(QString::number(gameSoundSlider->getValue() * 100), sliderPos - widthButton/4, 3 * heightButton / 2 - 5,  16);
    //addToGroup(gameSoundValue);

    musicSlider = new Slider(0,0,200,200);


    //musicValue = new Text(QString::number(musicSlider->getValue() * 100), sliderPos - widthButton/4, 5 * heightButton / 2 - 5,  16);
    //addToGroup(musicValue);

    soundEffectSlider = new Slider(0,0,200,200);

    //soundEffectValue = new Text(QString::number(soundEffectSlider->getValue() * 100), sliderPos - widthButton/4, 7 * heightButton / 2 - 5,  16);
    //addToGroup(soundEffectValue);

    addToGroup(background);

    addItem(gameSoundText,0,0);
    addItem(musicText,1,0);
    addItem(soundEffectText,2,0);
    addItem(backButton,3,0);
    addItem(gameSoundSlider,4,0);
    addItem(musicSlider,5,0);
    addItem(soundEffectSlider,6,0);

    QObject::connect(gameSoundSlider, &Slider::valueChanged, [](float value) {
        Widget::sceneData.soundManager->setCategoryVolume(SoundManager::Game, value);
    });

    QObject::connect(musicSlider, &Slider::valueChanged, [](float value) {
        Widget::sceneData.soundManager->setCategoryVolume(SoundManager::Music, value);
    });

    QObject::connect(soundEffectSlider, &Slider::valueChanged, [](float value) {
        Widget::sceneData.soundManager->setCategoryVolume(SoundManager::Effect, value);
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });
}

void SoundSettingsMenu::setupConnections() {
    // Connexion du slider Game Sound

}

void SoundSettingsMenu::resize()
{

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    /*background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    gameSoundText->setTextPos(middle, backgroudMenuY + offset);
    gameSoundText->setFontSize(fontSize);

    musicText->setTextPos(middle, backgroudMenuY + offset + heightButton + offset/2);
    musicText->setFontSize(fontSize);

    soundEffectText->setTextPos(middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2);
    soundEffectText->setFontSize(fontSize);

    //gameSoundValue->setTextPos(middle + widthButton/3, 3 * heightButton / 2 - 5);
    //musicValue->setTextPos(middle + widthButton/3, 5 * heightButton / 2 - 5);
    //soundEffectValue->setTextPos(middle + widthButton/3, 7 * heightButton / 2 - 5);

    gameSoundSlider->setSliderPos(middle * 1.5, backgroudMenuY + offset + 10);
    gameSoundSlider->setSliderSize(widthButton/2, heightButton/4);

    musicSlider->setSliderPos(middle * 1.5, backgroudMenuY + offset + heightButton + offset/2 + 10);
    musicSlider->setSliderSize(widthButton/2, heightButton/4);

    soundEffectSlider->setSliderPos(middle * 1.5, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2 + 10);
    soundEffectSlider->setSliderSize(widthButton/2, heightButton/4);

    backButton->setButtonPos(middle, backgroudMenuY + offset + heightButton + offset/2 + heightButton + offset/2 + heightButton + offset/2);
    backButton->setButtonSize(widthButton, heightButton);*/

}

void SoundSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        gameSoundText->setText("Game Sound");
        musicText->setText("Music");
        soundEffectText->setText("Sound Effect");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        gameSoundText->setText("Son Game");
        musicText->setText("Musique");
        soundEffectText->setText("Effet son");
        backButton->setText("Retour");
    }
};
