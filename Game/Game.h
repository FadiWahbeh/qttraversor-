#ifndef GAME_H
#define GAME_H

#include <QMap>
#include <QString>
#include <QSet>
#include <QTimer>
#include <QObject>

#include "Map.h"
#include "Player.h"
#include "MiniMap.h"

class Game : public QObject {
    Q_OBJECT

public:
    explicit Game();
    ~Game();

    void loadMap(const QString& name);
    void loadMap(const QString& name, const QVector<QVector<int>>& tileData, const QVector<QVector<int>>& collisionData, const QPoint& playerStart);
    void unloadMap();

    void setPlayerName(const QString& playerName);
    const QString& getPlayerName() { return m_playerName; }

    void setPlayers(const QVector<QString>& names);

    void setPlayerPos(const QString& playerName, QPointF position);

    void update();

    Map* getCurrentMap() { return m_currentMap; }
    const MapInfo& getMapInfos(const QString& name) { return m_maps[name]; }

    void closePauseMenu();

private:
    //QPointF m_lastCameraPos;

    void centerCameraOnPlayer();

    QMap<QString, MapInfo> m_maps;
    Map* m_currentMap;

    QString m_playerName;
    Player* m_currentPlayer;
    QMap<QString, Player*> m_players;

    MiniMap *m_miniMap;

    bool m_pauseMenu;
    bool m_canMove = true;

    QTimer m_updateTimer;
    QTimer m_moveCooldownTimer;

    QVector<QMap<Direction, QVector<QPixmap>>> playerSprites;
};

#endif // GAME_H
