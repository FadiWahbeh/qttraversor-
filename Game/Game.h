#ifndef GAME_H
#define GAME_H

#include <QGraphicsItem>
#include <QObject>
#include <QMap>
#include <QString>

#include "Map.h"

class Game {
public:
    Game();

    void loadMap(const QString& name, const QVector<QString>& names);
    void unloadMap();

private:
    QMap<QString, MapInfo> maps;

    Map* currentMap;
};

#endif // GAME_H
