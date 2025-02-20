#include "Game.h"

#include "widget.h"
#include "Map.h"

#include "Engine/Inputs/InputManager.h"
#include "Engine/Network/Packets/PlayerPosPacket.h"

#include <QDebug>

Game::Game() : m_currentMap(nullptr), m_playerName(""), m_pauseMenu(false) {
    const int numCharacters = 4;

    playerSprites.resize(numCharacters);

    for (int i = 0; i < numCharacters; ++i) {
        playerSprites[i][UP] = {
            QPixmap(QString(":/textures/players/player_%1_up_0.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_up_1.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_up_2.png").arg(i))
        };

        playerSprites[i][DOWN] = {
            QPixmap(QString(":/textures/players/player_%1_down_0.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_down_1.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_down_2.png").arg(i))
        };

        playerSprites[i][RIGHT] = {
            QPixmap(QString(":/textures/players/player_%1_right_0.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_right_1.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_right_2.png").arg(i))
        };

        playerSprites[i][LEFT] = {
            QPixmap(QString(":/textures/players/player_%1_left_0.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_left_1.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_left_2.png").arg(i))
        };
    }

    QVector<QPixmap> setTextures_1 = {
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

    QVector<QPixmap> setTextures_2 = {
        QPixmap(":/textures/maps/grass_2_full_1.png"),              //0

        QPixmap(":/textures/maps/grass_2_top.png"),                 //1
        QPixmap(":/textures/maps/grass_2_right.png"),               //2
        QPixmap(":/textures/maps/grass_2_bottom.png"),              //3
        QPixmap(":/textures/maps/grass_2_right_bottom.png"),        //4
        QPixmap(":/textures/maps/grass_2_right_top.png"),           //5
        QPixmap(":/textures/maps/grass_2_left_top.png"),            //6
        QPixmap(":/textures/maps/grass_2_left_bottom.png"),         //7
        QPixmap(":/textures/maps/grass_2_left.png"),                //8

        QPixmap(":/textures/maps/grass_2_full_2.png")               //9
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
        QPixmap(":/textures/maps/grass_1.png"),                     //11
        QPixmap(":/textures/maps/dirt.png")                         //12
    };

    m_maps.insert("Map 1", { ":/levels/level1.txt",  setTextures_1, false});
    m_maps.insert("Map 2", { ":/levels/level2.txt",  setTextures_2, false});
    m_maps.insert("Procedural", { "",  rogue_like_textures, true});

    //m_miniMap = new MiniMap();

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
    Widget::sceneData.menuManager->closeMenu();
}

void Game::update() {
    if (InputManager::instance().isKeyPressed(Qt::Key_Escape)) {
        m_pauseMenu = true;
        Widget::sceneData.menuManager->switchMenu("PauseMenu");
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

                    //m_miniMap->updateMiniMap(pos);

                    m_canMove = false;
                    m_moveCooldownTimer.start(180);

                    if (Widget::sceneData.networkManager->getState() == NetworkManager::InGame) {
                        PlayerPosPacket playerPosPacket(m_playerName, m_currentPlayer->getPosition());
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
    for (int i = 0; i < names.size(); i++) {
        m_players[names[i]] = new Player(m_currentMap->getPlayerStartPosition().x(), m_currentMap->getPlayerStartPosition().y(), m_currentMap->getCellWidth(), m_currentMap->getCellHeight());
        m_players[names[i]]->setPlayerTextures(playerSprites[i]);
        Widget::sceneData.scene->addItem(m_players[names[i]]);

        if (names[i] == m_playerName) {
            m_currentPlayer = m_players[names[i]];
            centerCameraOnPlayer();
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
        if (m_players[playerName]) {
            m_players[playerName]->setPosition(position);
        }
    }
}

void Game::loadMap(const QString& name) {
    closePauseMenu();
    m_currentMap = new Map(m_maps[name]);
    m_currentMap->loadLevel();

    Widget::sceneData.scene->addItem(m_currentMap);

    //m_miniMap->loadMap(m_currentMap->getCollisionData(), m_currentMap->getBossPosition(), m_currentMap->getShopPosition(), m_currentMap->getTreasurePosition());
    //Widget::sceneData.scene->addItem(m_miniMap);

    //if (m_currentPlayer) {
        //m_miniMap->updateMiniMap(m_currentPlayer->getPosition().toPoint());
    //}

    Widget::sceneData.scene->setSceneRect(m_currentMap->boundingRect());
}

void Game::loadMap(const QString& name, const QVector<QVector<int>>& tileData, const QVector<QVector<int>>& collisionData, const QPoint& playerStart) {
    closePauseMenu();
    m_currentMap = new Map(m_maps[name]);
    m_currentMap->loadLevel(tileData, collisionData, playerStart);

    Widget::sceneData.scene->addItem(m_currentMap);

    //m_miniMap->loadMap(m_currentMap->getCollisionData(), m_currentMap->getBossPosition(), m_currentMap->getShopPosition(), m_currentMap->getTreasurePosition());
    //Widget::sceneData.scene->addItem(m_miniMap);

    //if (m_currentPlayer) {
        //m_miniMap->updateMiniMap(m_currentPlayer->getPosition().toPoint());
    //}

    Widget::sceneData.scene->setSceneRect(QRect(0, 0, m_currentMap->boundingRect().x(), m_currentMap->boundingRect().y()));
}

void Game::unloadMap() {
    if (m_currentMap) {
        Widget::sceneData.scene->removeItem(m_currentMap);
    }
    //if (m_miniMap) {
        //Widget::sceneData.scene->removeItem(m_miniMap);
    //}

    for (const QString& name : m_players.keys()) {
        Widget::sceneData.scene->removeItem(m_players[name]);
    }

    m_players.clear();

    Widget::sceneData.networkManager->resetNetwork();

    Widget::sceneData.scene->setSceneRect(QRect(0, 0, Widget::sceneData.width, Widget::sceneData.height));
    Widget::sceneData.view->centerOn(0, 0);
    Widget::sceneData.menuManager->resizeMenus();
}

void Game::centerCameraOnPlayer() {
    if (m_currentMap) {
        if (m_currentPlayer) {
            Widget::sceneData.view->centerOn(m_currentPlayer);
        }
    }
}
