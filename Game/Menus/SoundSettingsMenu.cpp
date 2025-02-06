#include "SoundSettingsMenu.h"

#include "Engine/Menus/MenuManager.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SoundSettingsMenu::SoundSettingsMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}



void SoundSettingsMenu::setup() {
    panel = new Panel(200, 220, 200, 100, Qt::blue);
    panel->setColor(Qt::red);
    //panel->setTexture(":/textures/grass.png");
    panel->setCornerRadius(15);
    addToGroup(panel);

    gameSoundText = new Text("Game Sound", 200, 220, 16);
    addToGroup(gameSoundText);

    musicText = new Text("Music", 200, 260, 16);
    addToGroup(musicText);

    soundEffectText = new Text("Sound Effect ", 200, 300, 16);
    addToGroup(soundEffectText);

    gameSoundValue = new Text("50", 500, 220, 16);
    addToGroup(gameSoundValue);

    musicValue = new Text("50", 500, 260, 16);
    addToGroup(musicValue);

    soundEffectValue = new Text("50", 500, 300, 16);
    addToGroup(soundEffectValue);

    backButton = new Button("Retour", 200, 380, 150, 50);
    addToGroup(backButton);

    gameSoundSlider = new Slider(350, 220, 150, 20);
    addToGroup(gameSoundSlider);

    musicSlider = new Slider(350, 260, 150, 20);
    addToGroup(musicSlider);

    soundEffectSlider = new Slider(350, 300, 150, 20);
    addToGroup(soundEffectSlider);

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(gameSoundSlider, &Slider::valueChanged, [this](float value) {
        //qDebug() << "Volume réglé à :" << value*100;
        gameSoundValue->setText(QString::number((value*100)));
    });

    QObject::connect(musicSlider, &Slider::valueChanged, [this](float value) {
        //qDebug() << "Volume réglé à :" << value*100;
        musicValue->setText(QString::number((value*100)));
    });

    QObject::connect(soundEffectSlider, &Slider::valueChanged, [this](float value) {
        //qDebug() << "Volume réglé à :" << value*100;
        soundEffectValue->setText(QString::number((value*100)));
    });
}
