#include "MainMenu.h"

#include "widget.h"

#include <QApplication>

MainMenu::MainMenu() : Menu() {
    setup();
}

MainMenu::~MainMenu() {

}

void MainMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;

    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    addToGroup(background);

    settingsButton = new Button("", 0, 0, 60, 60);
    settingsButton->setTexture(":/textures/gear.png", ":/textures/gear.png", "");
    addToGroup(settingsButton);

    playSoloButton = new Button(QObject::tr("Solo"), middle, heightButton +5, widthButton, heightButton);
    playSoloButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    playSoloButton->setCornerRadius(15);
    addToGroup(playSoloButton);

    playMultiButton = new Button("Multiplayer", middle, (heightButton + 5) * 2, widthButton, heightButton);
    playMultiButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    playMultiButton->setCornerRadius(15);
    addToGroup(playMultiButton);

    tutoButton = new Button("Tuto", middle, (heightButton + 5) * 3, widthButton, heightButton);
    tutoButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    tutoButton->setCornerRadius(15);
    addToGroup(tutoButton);

    exitButton = new Button("Quit", middle, (heightButton + 5) * 4, widthButton, heightButton);
    exitButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    exitButton->setCornerRadius(15);
    addToGroup(exitButton);

    QObject::connect(playSoloButton, &Button::clicked, []() {
        qDebug() << "Lancer le jeu en Solo";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SoloSettingsMenu");
    });


    QObject::connect(playMultiButton, &Button::clicked, []() {
        qDebug() << "Lancer le jeu en Multi";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MultiSettingsMenu");
    });

    QObject::connect(settingsButton, &Button::clicked, []() {
        qDebug() << "Ouvrir les paramètres";
        Widget::sceneData.soundManager->playSound("engrenage");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(tutoButton, &Button::clicked, []() {
        qDebug() << "Ouvrir le tuto";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("TutoMenu");
    });

    QObject::connect(exitButton, &Button::clicked, []() {
        qDebug() << "Quitter le jeu";
        Widget::sceneData.soundManager->playSound("rclick");
        QApplication::quit();
    });
}

void MainMenu::resize() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;

    background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    playSoloButton->setButtonPos(middle, heightButton +5);
    playSoloButton->setButtonSize(widthButton, heightButton);

    playMultiButton->setButtonPos(middle, (heightButton + 5) * 2);
    playMultiButton->setButtonSize(widthButton, heightButton);

    tutoButton->setButtonPos(middle, (heightButton + 5) * 3);
    tutoButton->setButtonSize(widthButton, heightButton);

    exitButton->setButtonPos(middle, (heightButton + 5) * 4);
    exitButton->setButtonSize(widthButton, heightButton);
}

void MainMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        playSoloButton->setText("Solo");
        playMultiButton->setText("Multiplayer");
        tutoButton->setText("Tutorial");
        exitButton->setText("Quit");
    }
    else if(Widget::sceneData.language == "FR")
    {
        playSoloButton->setText("Seul");
        playMultiButton->setText("Multijoueur");
        tutoButton->setText("Tutoriel");
        exitButton->setText("Quitter");
    }
};
