#include "InGameSoundSettingsMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

InGameSoundSettingsMenu::InGameSoundSettingsMenu() : Menu() {
    setup();
}

void InGameSoundSettingsMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;

    int widthSlider = 4 * widthButton / 5;
    int heightSlider = heightButton / 4;

    int middle = Widget::sceneData.width/2 -  widthButton;
    int sliderPos = Widget::sceneData.width/2;

    int nbButtons = 5;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    backgroundMenu = new Panel(middle - offset/2, backgroudMenuY, widthButton + offset, backgroudMenuHeight);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    gameSoundText = new Text("Game Sound", middle + 5, 3 * heightButton / 2 - 5, 16);
    addToGroup(gameSoundText);

    musicText = new Text("Music", middle + 5, 5 * heightButton / 2 - 5, 16);
    addToGroup(musicText);

    soundEffectText = new Text("Sound Effect", middle + 5, 7 * heightButton / 2 - 5, 16);
    addToGroup(soundEffectText);

    backButton = new Button("Back", middle + widthButton/2, (heightButton + 5) * 4 + heightButton/4, widthButton, heightButton/2);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    gameSoundSlider = new Slider(sliderPos, 3 * heightButton / 2 - 5, widthSlider, heightSlider);
    addToGroup(gameSoundSlider);

    //gameSoundValue = new Text(QString::number(gameSoundSlider->getValue() * 100), sliderPos - widthButton/4, 3 * heightButton / 2 - 5,  16);
    //addToGroup(gameSoundValue);

    musicSlider = new Slider(sliderPos, 5 * heightButton / 2, widthSlider, heightSlider);
    addToGroup(musicSlider);

    //musicValue = new Text(QString::number(musicSlider->getValue() * 100), sliderPos - widthButton/4, 5 * heightButton / 2 - 5,  16);
    //addToGroup(musicValue);

    soundEffectSlider = new Slider(sliderPos, 7 * heightButton / 2 + 5, widthSlider, heightSlider);
    addToGroup(soundEffectSlider);

    //soundEffectValue = new Text(QString::number(soundEffectSlider->getValue() * 100), sliderPos - widthButton/4, 7 * heightButton / 2 - 5,  16);
    //addToGroup(soundEffectValue);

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
