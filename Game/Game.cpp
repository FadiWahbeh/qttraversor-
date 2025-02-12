#include "Game.h"

#include "widget.h"

#include "Map.h"
#include "Level.h"

#include <QDebug>

Game::Game() {
    maps.insert("Map 1", new Map(":/levels/level1.txt"));
}

void Game::loadMap(const QString& name) {
    qDebug() << "try to load map";
    if (maps.contains(name) && maps[name] != nullptr) {
        qDebug() << "load map";
        Widget::sceneData.scene->addItem(maps[name]);
        //Level* level = maps[name]->getCurrentLevel();
        //if (level) {
        Map* map = maps[name];
        if (map) {
            qDebug() << "map";
            //Level* level = map->getCurrentLevel();
            //if (level) {
                //qDebug() << "level";
                //int rows = level->getRows();
            //}
        }
            player = new Player(0, 0, 32, 32, maps[name]);
        //} else {
        //    qDebug() << "Erreur : getCurrentLevel() a retourné nullptr";
        //}
    } else {
        qDebug() << "Erreur : la carte demandée n'existe pas";
    }
}
