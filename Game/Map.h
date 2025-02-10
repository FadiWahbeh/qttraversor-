#ifndef MAP_H
#define MAP_H

#include "Level.h"
#include <QGraphicsItem>
#include <QString>

class Map : public QGraphicsItem {
public:
    Map(const QString &level1Path, const QString &level2Path,
        const QString &level3Path, const QString &level4Path, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void setMapSize(qreal width, qreal height);

private:
    QVector<Level*> levels;

    //QRectF mapRect;
};

#endif // MAP_H
