#include "Map.h"

#include "widget.h"

Map::Map(const QString &levelPath, QGraphicsItem *parent) : QGraphicsItem(parent) {
    level = new Level(levelPath, this);
}

QRectF Map::boundingRect() const {
    return QRectF(0, 0, Widget::sceneData.width, Widget::sceneData.height);
}

Level* Map::getCurrentLevel() {
    return level;
}

void Map::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(painter);
    Q_UNUSED(option);
    Q_UNUSED(widget);
}
