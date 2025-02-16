#include "Game.h"

#include "widget.h"
#include "Map.h"

#include "Engine/Inputs/InputManager.h"
#include "Engine/Network/Packets/SendPositionPacket.h"

#include <QDebug>

Game::Game() : currentMap(nullptr), m_playerName(""), pauseMenu(false) {
    QVector<QPixmap> textures = {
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
    };

    maps.insert("Map 1", { ":/levels/level1.txt", ":/levels/level1collisions.txt",  textures, false});
    maps.insert("Procedural", { "", "",  textures, true});

    connect(&updateTimer, &QTimer::timeout, this, &Game::update);
    updateTimer.start(32);

    moveCooldownTimer.setSingleShot(true);
    connect(&moveCooldownTimer, &QTimer::timeout, this, [this]() {
        canMove = true;
    });
}

Game::~Game() {

}

void Game::closePauseMenu() {
    pauseMenu = false;
    Widget::sceneData.menuManager->disableOverlay();
}

void Game::update() {
    if (InputManager::instance().isKeyPressed(Qt::Key_Escape)) {
        pauseMenu = true;
        Widget::sceneData.menuManager->enableOverlay("PauseMenu");
    }

    if (currentMap && !pauseMenu && canMove) {
        Player* player = currentMap->getPlayer(m_playerName);
        if (player) {
            int x = 0;
            int y = 0;

            if (InputManager::instance().isKeyPressed(Qt::Key_Z)) y = -1;
            if (InputManager::instance().isKeyPressed(Qt::Key_Q)) x = -1;
            if (InputManager::instance().isKeyPressed(Qt::Key_S)) y = 1;
            if (InputManager::instance().isKeyPressed(Qt::Key_D)) x = 1;

            if (x != 0 || y != 0) {
                int newX = player->getPosition().x() + (x * player->getDeltaX());
                int newY = player->getPosition().y() + (y * player->getDeltaY());
                if (currentMap->canMoveTo(newX, newY)) {
                    QPointF pos(newX, newY);
                    player->setPosition(pos);
                    centerCameraOnPlayer();

                    QPointF topLeft = Widget::sceneData.view->mapToScene(Widget::sceneData.view->viewport()->rect().topLeft());
                    float offsetX = topLeft.x() + Widget::sceneData.view->viewport()->width() - currentMap->getMiniMap()->boundingRect().width() - 10;
                    float offsetY = topLeft.y() + 10;

                    currentMap->updateMiniMap(QPoint(pos.x() / player->getDeltaX(), pos.y() / player->getDeltaY()), QPoint(offsetX, offsetY));

                    canMove = false;
                    moveCooldownTimer.start(180);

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
}

//void Game::launchGame(const QString& name, const QVector<QString>& names) {
    //closePauseMenu();
    //loadMap(name, names);
    //Widget::sceneData.scene->addItem(currentMap);
    //Widget::sceneData.scene->setSceneRect(currentMap->boundingRect());
//}

void Game::setPlayerName(const QString& playerName) {
    m_playerName = playerName;
}

void Game::setPlayerPos(const QString& playerName, QPointF position) {
    if (playerName != m_playerName) {
        getCurrentMap()->getPlayer(playerName)->setPosition(position);
    }
}

void Game::loadMap(const QString& name, const QVector<QString>& names) {
    currentMap = new Map(maps[name]);
    currentMap->loadLevel(names);
    Widget::sceneData.scene->addItem(currentMap);
    Widget::sceneData.scene->setSceneRect(currentMap->boundingRect());
}

void Game::unloadMap() {
    if (currentMap) {
        Widget::sceneData.scene->removeItem(currentMap);
        delete currentMap;
        currentMap = nullptr;
    }
}

void Game::centerCameraOnPlayer() {
    if (currentMap) {
        Player* player = currentMap->getPlayer(m_playerName);
        if (player) {
            Widget::sceneData.view->centerOn(player);
        }
    }
}
