#include "InGameSoundSettingsMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

InGameSoundSettingsMenu::InGameSoundSettingsMenu() : Menu() {
    setup();
}

void InGameSoundSettingsMenu::setup() {
    gameSoundText = new Text("Game Sound", 0,0,20);


    musicText = new Text("Music", 0,0,20);


    soundEffectText = new Text("Sound Effect", 0,0,20);


    backButton = new Button("Back", 0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);


    gameSoundSlider = new Slider(0, 0, 200, 200);


    //gameSoundValue = new Text(QString::number(gameSoundSlider->getValue() * 100), sliderPos - widthButton/4, 3 * heightButton / 2 - 5,  16);
    //addToGroup(gameSoundValue);

    musicSlider = new Slider(0,0,200,200);


    //musicValue = new Text(QString::number(musicSlider->getValue() * 100), sliderPos - widthButton/4, 5 * heightButton / 2 - 5,  16);
    //addToGroup(musicValue);

    soundEffectSlider = new Slider(0,0,200,200);


    //soundEffectValue = new Text(QString::number(soundEffectSlider->getValue() * 100), sliderPos - widthButton/4, 7 * heightButton / 2 - 5,  16);
    //addToGroup(soundEffectValue);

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
        Widget::sceneData.menuManager->enableOverlay("InGameSettingsMenu");
    });
}

void InGameSoundSettingsMenu::resize()
{

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    /*backgroundMenu->setPanelPos(viewX + middle - offset/2, viewY + backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset*4, backgroudMenuHeight); // +50 pour plus de largeur

    gameSoundText->setTextPos(viewX + middle, viewY + backgroudMenuY + offset);
    gameSoundText->setFontSize(widthButton / 14);

    musicText->setTextPos(viewX + middle, viewY + backgroudMenuY + offset + heightButton + offset);
    musicText->setFontSize(widthButton / 14);

    soundEffectText->setTextPos(viewX + middle, viewY + backgroudMenuY + offset + (heightButton + offset) * 2);
    soundEffectText->setFontSize(widthButton / 14);

    gameSoundSlider->setSliderPos(viewX + middle + widthButton / 2 + offset*2, viewY + backgroudMenuY + offset);
    gameSoundSlider->setSliderSize(widthButton / 2, heightButton / 4);

    musicSlider->setSliderPos(viewX + middle + widthButton / 2 + offset*2, viewY + backgroudMenuY + offset + heightButton + offset);
    musicSlider->setSliderSize(widthButton / 2, heightButton / 4);

    soundEffectSlider->setSliderPos(viewX + middle + widthButton / 2 + offset*2, viewY + backgroudMenuY + offset + (heightButton + offset) * 2);
    soundEffectSlider->setSliderSize(widthButton / 2, heightButton / 4);

    backButton->setButtonPos(viewX + middle + offset *1.5, viewY + backgroudMenuY + offset + (heightButton + offset) * 3);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void InGameSoundSettingsMenu::changeLanguage(){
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
}
