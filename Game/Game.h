#ifndef GAME_H
#define GAME_H

#include <QMap>
#include <QString>
#include <QSet>
#include <QTimer>
#include <QObject>

#include "Map.h"

class Game : public QObject {
    Q_OBJECT

public:
    explicit Game();
    ~Game();

    void loadMap(const QString& name, const QVector<QString>& names);
    void unloadMap();

    void setPlayerName(const QString& playerName) { m_playerName = playerName; }
    const QString& getPlayerName() { return m_playerName; }

    void setPlayerPos(const QString& playerName, QPointF position);

    void update();

    Map* getCurrentMap() { return currentMap; }

    void closePauseMenu();

private:
    QMap<QString, MapInfo> maps;
    Map* currentMap;
    QString m_playerName;

    bool pauseMenu;
    bool canMove = true;

    QTimer updateTimer;
    QTimer moveCooldownTimer;
};

#endif // GAME_H
