#include "Game.h"

#include "widget.h"

#include "Map.h"

#include <QDebug>

Game::Game() : currentMap(nullptr) {
    maps.insert("Map 1", { ":/levels/level1.txt",  {
        QPixmap(":/textures/maps/grass_1.png"), //0

        QPixmap(":/textures/maps/grass_top_1.png"), //1
        QPixmap(":/textures/maps/grass_right_1.png"), //2
        QPixmap(":/textures/maps/grass_bottom_1.png"), //3
        QPixmap(":/textures/maps/grass_right_bottom_1.png"), //4
        QPixmap(":/textures/maps/grass_right_top_1.png"), //5
        QPixmap(":/textures/maps/grass_left_top_1.png"), //6
        QPixmap(":/textures/maps/grass_left_bottom_1.png"), //7
        QPixmap(":/textures/maps/grass_left.png"), //8

        QPixmap(":/textures/maps/dirt.png"), //9

        QPixmap(":/textures/maps/grass_left_bottom_corner.png"), //10
        QPixmap(":/textures/maps/grass_right_bottom_corner.png"), //11
        QPixmap(":/textures/maps/grass_right_top_corner.png"), //12
        QPixmap(":/textures/maps/grass_left_top_corner.png"), //13

        QPixmap(":/textures/maps/water_top.png"), //14
        QPixmap(":/textures/maps/water_right.png"), //15
        QPixmap(":/textures/maps/water_bottom.png"), //16
        QPixmap(":/textures/maps/water_right_bottom.png"), //17
        QPixmap(":/textures/maps/water_right_top.png"), //18
        QPixmap(":/textures/maps/water_left_top.png"), //19
        QPixmap(":/textures/maps/water_left_bottom.png"), //20
        QPixmap(":/textures/maps/water_left.png"), //21

        QPixmap(":/textures/maps/water.png") //22
    }});
}

void Game::loadMap(const QString& name, const QVector<QString>& names) {
    /*qDebug() << "try to load map";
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
    }*/

    currentMap = new Map(maps[name]);
    currentMap->loadLevel(names);
    Widget::sceneData.scene->addItem(currentMap);
}

void Game::unloadMap() {
    if (currentMap) {
        Widget::sceneData.scene->removeItem(currentMap);
        delete currentMap;
    }
}
