#ifndef MAP_H
#define MAP_H

#include <QGraphicsItem>
#include <QString>

#include "Player.h"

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

private:
    QString levelPath;

    QMap<QString, Player*> players;

    QVector<QVector<int>> tileData;
    QVector<QVector<int>> collisionData;
    QVector<QVector<int>> itemData;

    MapInfo mapInfos;

    int rows;
    int cols;

    int cellWidth;
    int cellHeight;
};

#endif // MAP_H
