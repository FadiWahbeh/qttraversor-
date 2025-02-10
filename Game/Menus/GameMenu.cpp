#include "GameMenu.h"

#include "widget.h"

#include <QApplication>

GameMenu::GameMenu() : Menu() {
    setup();
}

GameMenu::~GameMenu() {

}

void GameMenu::setup() {
    map = new Map(":/levels/level1.txt", ":/levels/level2.txt", ":/levels/level3.txt", ":/levels/level4.txt");
    addToGroup(map);
}

void GameMenu::resize() {
    map->setMapSize(Widget::sceneData.width, Widget::sceneData.height);
}
