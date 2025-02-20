#include "SoloGameMenu.h"

#include "widget.h"

#include <QApplication>

SoloGameMenu::SoloGameMenu() : Menu() {
    setup();
}


void SoloGameMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    addToGroup(background);

    startButton = new Button("Start Game", 0,0,200,200);
    startButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    addToGroup(startButton);

    mapText = new Text("Map",0,0,20);
    addToGroup(mapText);

    QStringList mapMultiChoiceOption = { "Map 1" };

    mapMultiChoiceButton = new MultiChoiceButton(0,0,200,200, mapMultiChoiceOption);
    mapMultiChoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    addToGroup(mapMultiChoiceButton);


    difficultyText = new Text("Difficulty", 0,0,20);
    addToGroup(difficultyText);

    QStringList difficultyChoiceOption = { "Normal", "Hard", "Easy" };

    difficultyChoiceButton = new MultiChoiceButton(0,0,200,200, difficultyChoiceOption);
    difficultyChoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    addToGroup(difficultyChoiceButton);

    backButton = new Button("Back", 0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(startButton, &Button::clicked, [this]() {
        qDebug() << "Lancement du jeu...";
        Widget::sceneData.soundManager->playSound("start");
        Widget::sceneData.menuManager->closeMenu();

        Widget::sceneData.game->setPlayerName("local");
        Widget::sceneData.game->loadMap(mapMultiChoiceButton->getCurrentOption());
        Widget::sceneData.game->setPlayers({"local"});
    });

    QObject::connect(backButton, &Button::clicked, [this]() {
        qDebug() << "Retour au menu principal";
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SoloSettingsMenu");
    });
}

void SoloGameMenu::resize() {

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    /*background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    startButton->setButtonPos(middle, heightButton +5);
    startButton->setButtonSize(widthButton, heightButton);

    mapText->setTextPos(middle, backgroudMenuY + offset + heightButton + offset);
    mapMultiChoiceButton->setMultiChoiceButtonPos(middle + widthButton/2, backgroudMenuY + 2 * offset + heightButton);
    mapMultiChoiceButton->setMultiChoiceButtonSize(widthButton * 1/2, heightButton * 1/2);

    difficultyText->setTextPos(middle, backgroudMenuY + offset + 2 * (heightButton + offset) - heightButton/4);
    difficultyChoiceButton->setMultiChoiceButtonPos(middle + widthButton/2, backgroudMenuY + 2 * offset + 2 * heightButton);
    difficultyChoiceButton->setMultiChoiceButtonSize(widthButton * 1/2, heightButton * 1/2);

    backButton->setButtonPos(middle, backgroudMenuY + offset + heightButton * 3 + offset);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void SoloGameMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        startButton->setText("Start");
        mapText->setText("Map");
        difficultyText->setText("Difficulty");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        startButton->setText("Commencer");
        mapText->setText("Carte");
        difficultyText->setText("Difficulté");
        backButton->setText("Retour");
    }
};

