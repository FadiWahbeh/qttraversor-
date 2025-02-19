#include "Game.h"

#include "widget.h"
#include "Map.h"

#include "Engine/Inputs/InputManager.h"
#include "Engine/Network/Packets/SendPositionPacket.h"

#include <QDebug>

Game::Game() : m_currentMap(nullptr), m_playerName(""), m_pauseMenu(false) {
    QVector<QPixmap> textures = {
        QPixmap(":/textures/maps/grass_1.png"),                     //0

        QPixmap(":/textures/maps/grass_top_1.png"),                 //1
        QPixmap(":/textures/maps/grass_right_1.png"),               //2
        QPixmap(":/textures/maps/grass_bottom_1.png"),              //3
        QPixmap(":/textures/maps/grass_right_bottom_1.png"),        //4
        QPixmap(":/textures/maps/grass_right_top_1.png"),           //5
        QPixmap(":/textures/maps/grass_left_top_1.png"),            //6
        QPixmap(":/textures/maps/grass_left_bottom_1.png"),         //7
        QPixmap(":/textures/maps/grass_left.png"),                  //8

        QPixmap(":/textures/maps/dirt.png"),                        //9

        QPixmap(":/textures/maps/grass_left_bottom_corner.png"),    //10
        QPixmap(":/textures/maps/grass_right_bottom_corner.png"),   //11
        QPixmap(":/textures/maps/grass_right_top_corner.png"),      //12
        QPixmap(":/textures/maps/grass_left_top_corner.png"),       //13

        QPixmap(":/textures/maps/water_top.png"),                   //14
        QPixmap(":/textures/maps/water_right.png"),                 //15
        QPixmap(":/textures/maps/water_bottom.png"),                //16
        QPixmap(":/textures/maps/water_right_bottom.png"),          //17
        QPixmap(":/textures/maps/water_right_top.png"),             //18
        QPixmap(":/textures/maps/water_left_top.png"),              //19
        QPixmap(":/textures/maps/water_left_bottom.png"),           //20
        QPixmap(":/textures/maps/water_left.png"),                  //21

        QPixmap(":/textures/maps/water.png")                        //22
    };

    QVector<QPixmap> rogue_like_textures = {
        QPixmap(":/textures/maps/brick.png"),                       //0
        QPixmap(":/textures/maps/black.png"),                       //1

        QPixmap(":/textures/maps/dungeon_ground.png"),              //2
        QPixmap(":/textures/maps/dungeon_top.png"),                 //3
        QPixmap(":/textures/maps/dungeon_bottom.png"),              //4
        QPixmap(":/textures/maps/dungeon_left.png"),                //5
        QPixmap(":/textures/maps/dungeon_right.png"),               //6
        QPixmap(":/textures/maps/dungeon_bottom_left.png"),         //7
        QPixmap(":/textures/maps/dungeon_bottom_right.png"),        //8
        QPixmap(":/textures/maps/dungeon_top_left.png"),            //9
        QPixmap(":/textures/maps/dungeon_top_right.png"),           //10
        QPixmap(":/textures/maps/grass_1.png"),
        QPixmap(":/textures/maps/dirt.png")
    };

    m_maps.insert("Map 1", { ":/levels/level1.txt",  textures, false});
    m_maps.insert("Procedural", { "",  rogue_like_textures, true});

    m_miniMap = new MiniMap(Widget::sceneData.width - 160, 10);

    connect(&m_updateTimer, &QTimer::timeout, this, &Game::update);
    m_updateTimer.start(32);

    m_moveCooldownTimer.setSingleShot(true);
    connect(&m_moveCooldownTimer, &QTimer::timeout, this, [this]() {
        m_canMove = true;
    });
}

Game::~Game() {

}

void Game::closePauseMenu() {
    m_pauseMenu = false;
    Widget::sceneData.menuManager->disableOverlay();
}

void Game::update() {
    if (InputManager::instance().isKeyPressed(Qt::Key_Escape)) {
        m_pauseMenu = true;
        Widget::sceneData.menuManager->enableOverlay("PauseMenu");
    }

    if (m_currentMap && !m_pauseMenu && m_canMove) {
        if (m_currentPlayer) {
            int x = 0;
            int y = 0;

            if (InputManager::instance().isKeyPressed(Qt::Key_Z)) y = -1;
            if (InputManager::instance().isKeyPressed(Qt::Key_Q)) x = -1;
            if (InputManager::instance().isKeyPressed(Qt::Key_S)) y = 1;
            if (InputManager::instance().isKeyPressed(Qt::Key_D)) x = 1;

            if (x != 0 || y != 0) {
                int newX = m_currentPlayer->getPosition().x() + x;
                int newY = m_currentPlayer->getPosition().y() + y;
                if (m_currentMap->canMoveTo(newX, newY)) {
                    QPoint pos(newX, newY);
                    m_currentPlayer->setPosition(pos);
                    centerCameraOnPlayer();

                    Widget::sceneData.menuManager->resizeMenus();

                    QPointF topLeft = Widget::sceneData.view->mapToScene(Widget::sceneData.view->viewport()->rect().topLeft());
                    float offsetX = topLeft.x() + Widget::sceneData.view->viewport()->width() - m_miniMap->boundingRect().width() - 10;
                    float offsetY = topLeft.y() + 10;

                    m_miniMap->updateMiniMap(pos, QPoint(offsetX, offsetY));

                    m_canMove = false;
                    m_moveCooldownTimer.start(180);

                    if (Widget::sceneData.networkManager->getState() == NetworkManager::InGame) {
                        SendPositionPacket playerPosPacket(m_playerName, m_currentPlayer->getPosition());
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

void Game::setPlayers(const QVector<QString>& names) {
    for (const QString& p : names) {
        m_players[p] = new Player(m_currentMap->getPlayerStartPosition().x(), m_currentMap->getPlayerStartPosition().y(), m_currentMap->getCellWidth(), m_currentMap->getCellHeight());
        Widget::sceneData.scene->addItem(m_players[p]);

        if (p == m_playerName) {
            m_currentPlayer = m_players[p];
        }
    }
}

void Game::setPlayerName(const QString& playerName) {
    m_playerName = playerName;
}

void Game::setPlayerPos(const QString& playerName, QPointF position) {
    if (!m_players.contains(playerName)) {
        qWarning() << "Player not found:" << playerName;
        return;
    }

    if (playerName != m_playerName) {
        m_players[playerName]->setPosition(position);
    }
}

void Game::loadMap(const QString& name) {
    qDebug() << "Loading map:" << name;

    closePauseMenu();

    if (!m_maps.contains(name)) {
        qWarning() << "Error: Map" << name << "does not exist in m_maps!";
        return;
    }

    m_currentMap = new Map(m_maps[name]);

    if (!m_currentMap) {
        qWarning() << "Error: Failed to create Map object!";
        return;
    }

    m_currentMap->loadLevel();
    Widget::sceneData.scene->addItem(m_currentMap);

    QPoint bossPos = m_currentMap->getBossPosition();
    QPoint shopPos = m_currentMap->getShopPosition();
    QPoint treasurePos = m_currentMap->getTreasurePosition();

    if (m_currentMap->getMapInfos().procedural) {
        if (bossPos.x() < 0 || bossPos.y() < 0 || shopPos.x() < 0 || shopPos.y() < 0 || treasurePos.x() < 0 || treasurePos.y() < 0) {
            qWarning() << "Warning: One or more special positions are invalid!"
                       << " Boss:" << bossPos
                       << " Shop:" << shopPos
                       << " Treasure:" << treasurePos;
        }

        m_miniMap->loadMap(m_currentMap->getCollisionData(), bossPos, shopPos, treasurePos);
        Widget::sceneData.scene->addItem(m_miniMap);
    }

    QRectF mapBounds = m_currentMap->boundingRect();
    if (mapBounds.isEmpty()) {
        qWarning() << "Warning: boundingRect() is empty!";
    }
    qDebug() << "Setting scene rect to:" << mapBounds;

    Widget::sceneData.scene->setSceneRect(mapBounds);
}


void Game::loadMap(const QString& name, const QVector<QVector<int>>& tileData, const QVector<QVector<int>>& collisionData, const QPoint& playerStart) {
    qDebug() << "Loading map:" << name;

    closePauseMenu();

    if (!m_maps.contains(name)) {
        qWarning() << "Error: Map" << name << "does not exist in m_maps!";
        return;
    }

    if (tileData.isEmpty() || tileData[0].isEmpty()) {
        qWarning() << "Error: tileData is empty!";
        return;
    }
    if (collisionData.isEmpty() || collisionData[0].isEmpty()) {
        qWarning() << "Error: collisionData is empty!";
        return;
    }

    int rows = tileData.size();
    int cols = tileData[0].size();
    qDebug() << "TileData size: rows =" << rows << ", cols =" << cols;

    if (collisionData.size() != rows || collisionData[0].size() != cols) {
        qWarning() << "Error: collisionData dimensions do not match tileData dimensions!";
        return;
    }

    if (playerStart.x() < 0 || playerStart.x() >= cols || playerStart.y() < 0 || playerStart.y() >= rows) {
        qWarning() << "Error: playerStart position is out of bounds!" << playerStart;
        return;
    }

    m_currentMap = new Map(m_maps[name]);
    m_currentMap->loadLevel(tileData, collisionData, playerStart);

    Widget::sceneData.scene->addItem(m_currentMap);

    QPoint bossPos = m_currentMap->getBossPosition();
    QPoint shopPos = m_currentMap->getShopPosition();
    QPoint treasurePos = m_currentMap->getTreasurePosition();

    if (m_currentMap->getMapInfos().procedural) {
        if (bossPos.x() < 0 || bossPos.y() < 0 || shopPos.x() < 0 || shopPos.y() < 0 || treasurePos.x() < 0 || treasurePos.y() < 0) {
            qWarning() << "Warning: One or more special positions are invalid!"
                       << "Boss:" << bossPos
                       << "Shop:" << shopPos
                       << "Treasure:" << treasurePos;
        }

        m_miniMap->loadMap(m_currentMap->getTileData(), bossPos, shopPos, treasurePos);
        Widget::sceneData.scene->addItem(m_miniMap);
    }

    QRectF mapBounds = m_currentMap->boundingRect();
    if (mapBounds.isEmpty()) {
        qWarning() << "Warning: boundingRect() is empty!";
    }
    qDebug() << "Setting scene rect to:" << mapBounds;

    Widget::sceneData.scene->setSceneRect(mapBounds);
}


void Game::unloadMap() {
    if (m_currentMap) {
        Widget::sceneData.scene->removeItem(m_currentMap);
        delete m_currentMap;
        m_currentMap = nullptr;
    }
    Widget::sceneData.scene->setSceneRect(QRect(0, 0, Widget::sceneData.width, Widget::sceneData.height));
}

void Game::centerCameraOnPlayer() {
    if (m_currentMap) {
        if (m_currentPlayer) {
            Widget::sceneData.view->centerOn(m_currentPlayer);
        }
    }
}
