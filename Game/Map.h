#ifndef MAP_H
#define MAP_H

#include <QGraphicsItem>
#include <QString>

#include "Player.h"
#include "MiniMap.h"

struct MapInfo {
    QString filePath;
    QString collisionFilePath;
    QVector<QPixmap> textures;
};

class Map : public QGraphicsItem {
public:
    Map(const MapInfo &infos, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    int getCellWidth() { return cellWidth; }
    int getCellHeight() { return cellHeight; }

    void loadLevel(const QVector<QString>& names);

    Player* getPlayer(const QString& name);

    bool canMoveTo(int x, int y);

    QPoint getPlayerStartPosition() { return playerStartPosition; }

    void updateMiniMap(QPoint playerPosition, QPoint miniMapPosition);

    MiniMap* getMiniMap() { return miniMap; }

private:
    void generateLevel(int roomCount, int roomMinSize, int roomMaxSize, int mapMinSize, int mapMaxSize);
    void createRoom(int x, int y, int w, int h);
    void createCorridor(int x1, int y1, int x2, int y2);

    QString levelPath;

    QMap<QString, Player*> players;

    QVector<QVector<int>> tileData;
    QVector<QVector<int>> collisionData;

    MapInfo mapInfos;

    MiniMap *miniMap;

    QPoint playerStartPosition;

    int rows;
    int cols;

    int cellWidth;
    int cellHeight;
};

#endif // MAP_H
