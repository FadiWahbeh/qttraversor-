#include "SoundSettingsMenu.h"

#include "Engine/Menus/MenuManager.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SoundSettingsMenu::SoundSettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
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
    background->setTexture(":/textures/nuage.png");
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
    backButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    backButton->setTexture(":/textures/nuage_button.png", ":/textures/water.png", ":/textures/wall.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    gameSoundSlider = new Slider(sliderPos, 3 * heightButton / 2 - 5, widthSlider, heightSlider);
    addToGroup(gameSoundSlider);

    gameSoundValue = new Text("0", sliderPos - widthButton/4, 3 * heightButton / 2 - 5,  16);
    addToGroup(gameSoundValue);

    musicSlider = new Slider(sliderPos, 5 * heightButton / 2, widthSlider, heightSlider);
    addToGroup(musicSlider);

    musicValue = new Text("0", sliderPos - widthButton/4, 5 * heightButton / 2 - 5,  16);
    addToGroup(musicValue);

    soundEffectSlider = new Slider(sliderPos, 7 * heightButton / 2 + 5, widthSlider, heightSlider);
    addToGroup(soundEffectSlider);

    soundEffectValue = new Text("0", sliderPos - widthButton/4, 7 * heightButton / 2 - 5,  16);
    addToGroup(soundEffectValue);

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(gameSoundSlider, &Slider::valueChanged, [this](float value) {
        //qDebug() << "Volume réglé à :" << value*100;
        gameSoundValue->setText(QString::number(int(value*100)));
    });

    QObject::connect(musicSlider, &Slider::valueChanged, [this](float value) {
        //qDebug() << "Volume réglé à :" << value*100;
        musicValue->setText(QString::number(int(value*100)));
    });

    QObject::connect(soundEffectSlider, &Slider::valueChanged, [this](float value) {
        //qDebug() << "Volume réglé à :" << value*100;
        soundEffectValue->setText(QString::number(int(value*100)));
    });
}
