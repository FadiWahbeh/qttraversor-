#include "PauseMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

PauseMenu::PauseMenu() : Menu() {
    setup();
}

void PauseMenu::setup() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;

    int middle = Widget::sceneData.width/2 -  widthButton/2;

    int nbButtons = 5;
    int offset = 30;
    int backgroudMenuHeight = offset + (heightButton + offset/2) * nbButtons + offset/2;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    backgroundMenu = new Panel(middle - offset/2, backgroudMenuY, widthButton + offset, backgroudMenuHeight);
    backgroundMenu->setTexture(":/textures/gris.png");
    backgroundMenu->setCornerRadius(15);
    addToGroup(backgroundMenu);

    saveButton = new Button("Save", middle, backgroudMenuY + offset, widthButton, heightButton);
    saveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    saveButton->setCornerRadius(15);
    addToGroup(saveButton);

    loadSaveButton = new Button("Load Save", middle, backgroudMenuY + offset + heightButton + offset/2, widthButton, heightButton);
    loadSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    loadSaveButton->setCornerRadius(15);
    addToGroup(loadSaveButton);

    settingsButton = new Button("Settings", middle, backgroudMenuY + offset + 2 * heightButton + offset, widthButton, heightButton);
    settingsButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    settingsButton->setCornerRadius(15);
    addToGroup(settingsButton);

    backButton = new Button("Back", middle, backgroudMenuY + heightButton * 3 + offset * 2, widthButton, heightButton);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    mainMenuButton = new Button("Main Menu", middle, backgroudMenuY + heightButton * 4 + offset * 3, widthButton, heightButton);
    mainMenuButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    mainMenuButton->setCornerRadius(15);
    addToGroup(mainMenuButton);

    QObject::connect(saveButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.menuManager->switchMenu("InGameSaveMenu");
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.game->closePauseMenu();
    });

    QObject::connect(loadSaveButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.menuManager->switchMenu("InGameLoadMenu");
    });

    QObject::connect(settingsButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.menuManager->switchMenu("InGameSettingsMenu");
    });

    QObject::connect(mainMenuButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("click");
        Widget::sceneData.game->unloadMap();
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void PauseMenu::resize() {
    int widthButton = Widget::sceneData.width/4;
    int heightButton = Widget::sceneData.height/6 - 5;
    int middle = Widget::sceneData.width/2 -  widthButton/2;
    int nbButtons = 5;
    int offset = 30;
    int backgroudMenuHeight = offset/2 + (heightButton + offset/2) * nbButtons;
    int backgroudMenuY = Widget::sceneData.height/2 - backgroudMenuHeight/2;

    int viewX = -Widget::sceneData.view->viewportTransform().dx();
    int viewY = -Widget::sceneData.view->viewportTransform().dy();

    backgroundMenu->setPanelPos(viewX + middle - offset/2, viewY + backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    saveButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + offset/2);
    saveButton->setButtonSize(widthButton, heightButton);

    loadSaveButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton + offset * 1);
    loadSaveButton->setButtonSize(widthButton, heightButton);

    settingsButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton * 2 + offset * 1.5);
    settingsButton->setButtonSize(widthButton, heightButton);

    backButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton * 3 + offset * 2);
    backButton->setButtonSize(widthButton, heightButton);

    mainMenuButton->setButtonPos(viewX + middle, viewY + backgroudMenuY + heightButton * 4 + offset * 2.5);
    mainMenuButton->setButtonSize(widthButton, heightButton);
}

void PauseMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        saveButton->setText("Save");
        loadSaveButton->setText("Load");
        mainMenuButton->setText("Main Menu");
    }
    else if(Widget::sceneData.language == "FR")
    {
        saveButton->setText("Sauvegarder");
        loadSaveButton->setText("Charger");
        mainMenuButton->setText("Menu Principale");
    }
};
