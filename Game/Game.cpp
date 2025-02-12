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
        int cellWidth = 0;
        int cellHeight = 0;
        Map* map = maps[name];
        if (map) {
            qDebug() << "map";
            Level* level = map->getCurrentLevel();
            if (level) {
                qDebug() << "level";
                cellWidth = level->getCellWidth();
                cellHeight = level->getCellHeight();
            }
        }
        player = new Player(0, 0, cellWidth, cellHeight, maps[name]);
    } else {
        qDebug() << "Erreur : la carte demandée n'existe pas";
    }
}
