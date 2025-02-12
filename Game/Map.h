#ifndef MAP_H
#define MAP_H

#include "Level.h"
#include <QGraphicsItem>
#include <QString>

class Map : public QGraphicsItem {
public:
    Map(const QString &levelPath, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    Level* getCurrentLevel();

    int getNumber() { return 30; }

private:
    Level* level;
};

#endif // MAP_H
