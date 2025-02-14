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

    void setPlayerPos(const QString& playerName, const QPointF& position);

    void update();

    Map* getCurrentMap() { return currentMap; }

private:
    QMap<QString, MapInfo> maps;
    Map* currentMap;
    QString m_playerName;

    QTimer updateTimer;
};

#endif // GAME_H
