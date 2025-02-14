#include "Game.h"

#include "widget.h"
#include "Map.h"

#include "Engine/Inputs/InputManager.h"
#include "Engine/Network/Packets/PlayerPosPacket.h"
#include "Engine/Network/Packets/SendPositionPacket.h"

#include <QDebug>

Game::Game() : currentMap(nullptr), m_playerName("") {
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

    connect(&updateTimer, &QTimer::timeout, this, &Game::update);
    updateTimer.start(32);
}

void Game::update() {
    if (currentMap) {
        Player* player = currentMap->getPlayer(m_playerName);
        if (player) {
            int x = 0;
            int y = 0;

            if (InputManager::instance().isKeyPressed(Qt::Key_Z)) {
                y = -1;
            }
            if (InputManager::instance().isKeyPressed(Qt::Key_Q)) {
                x = -1;
            }
            if (InputManager::instance().isKeyPressed(Qt::Key_S)) {
                y = 1;
            }
            if (InputManager::instance().isKeyPressed(Qt::Key_D)) {
                x = 1;
            }

            if (x != 0 || y != 0) {
                player->move(x, y);

                if (Widget::sceneData.networkManager->getState() == NetworkManager::InGame) {
                    SendPositionPacket playerPosPacket(m_playerName, player->getPosition());
                    if (Widget::sceneData.networkManager->getRole() == NetworkManager::Server) {
                        Widget::sceneData.networkManager->sendToAll(playerPosPacket);
                    } else if (Widget::sceneData.networkManager->getRole() == NetworkManager::Client) {
                        Widget::sceneData.networkManager->sendPacketToServer(playerPosPacket);
                    }
                }
            }
        }
    }
}

void Game::setPlayerPos(const QString& playerName, QPointF position) {
    if (playerName != m_playerName) {
        qDebug() << "Packet recus: " << playerName << " - " << position.x() << "," << position.y();
        getCurrentMap()->getPlayer(playerName)->setPosition(position);
    }
}

void Game::loadMap(const QString& name, const QVector<QString>& names) {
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

Game::~Game() {

}
