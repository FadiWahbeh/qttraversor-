#ifndef MAP_H
#define MAP_H

#include "Level.h"
#include <QGraphicsItem>
#include <QString>

#include "Player.h"

class Map : public QGraphicsItem {
public:
    Map(const QString &levelPath, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    Level* getCurrentLevel();

private:
    Level* level;

    //QRectF mapRect;
};

#endif // MAP_H
