#ifndef GAME_H
#define GAME_H

#include <QGraphicsItem>
#include <QObject>
#include <QMap>
#include <QString>

#include "Player.h"
#include "Map.h"

class Game {
public:
    Game();

    void loadMap(const QString& name);

private:
    Player* player;

    QMap<QString, Map*> maps;
};

#endif // GAME_H
