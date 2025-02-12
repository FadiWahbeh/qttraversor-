#include "SoundSettingsMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SoundSettingsMenu::SoundSettingsMenu() : Menu() {
    setup();
}

void SoundSettingsMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;

    int widthSlider = 4 * widthButton / 5;
    int heightSlider = heightButton / 4;

    int middle = Widget::sceneData.width/2 -  widthButton;
    int sliderPos = Widget::sceneData.width/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    addToGroup(background);

    backgroundMenu = new Panel(middle, heightButton + 5, widthButton*2 , Widget::sceneData.height * 4/6);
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

    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    /*QObject::connect(gameSoundSlider, &Slider::valueChanged, [this](float value) {
        //qDebug() << "Volume réglé à :" << value*100;
        //gameSoundValue->setText(QString::number(int(value*100)));
    });

    QObject::connect(musicSlider, &Slider::valueChanged, [this](float value) {
        //qDebug() << "Volume réglé à :" << value*100;
        //musicValue->setText(QString::number(int(value*100)));
    });

    QObject::connect(soundEffectSlider, &Slider::valueChanged, [this](float value) {
        //qDebug() << "Volume réglé à :" << value*100;
        //soundEffectValue->setText(QString::number(int(value*100)));
    });*/
}

void SoundSettingsMenu::setupConnections() {
    // Connexion du slider Game Sound
    QObject::connect(gameSoundSlider, &Slider::valueChanged, [](float value) {
        Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.soundManager->setCategoryVolume(SoundManager::Game, value);
    });

    // Connexion du slider Music
    QObject::connect(musicSlider, &Slider::valueChanged, [](float value) {
        Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.soundManager->setCategoryVolume(SoundManager::Music, value);
    });

    // Connexion du slider Sound Effect
    QObject::connect(soundEffectSlider, &Slider::valueChanged, [](float value) {
        Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.soundManager->setCategoryVolume(SoundManager::Effect, value);
    });

    // Connexion du bouton Back
    QObject::connect(backButton, &Button::clicked, []() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });
}

void SoundSettingsMenu::resize()
{
    int widthButton = Widget::sceneData.width/3;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 4;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;
    int fontSize = widthButton/16;

    background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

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
    backButton->setButtonSize(widthButton, heightButton);

}
