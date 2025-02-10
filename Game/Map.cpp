#include "Map.h"

#include "widget.h"

Map::Map(const QString &level1Path, const QString &level2Path,
         const QString &level3Path, const QString &level4Path, QGraphicsItem *parent)
    : QGraphicsItem(parent) {
    levels.append(new Level(level1Path, this));
    //levels.append(new Level(level2Path, this));
    //levels.append(new Level(level3Path, this));
    //levels.append(new Level(level4Path, this));
}

QRectF Map::boundingRect() const {
    if (levels.isEmpty()) return QRectF();
    return QRectF(0, 0, Widget::sceneData.width, Widget::sceneData.height);
}

void Map::setMapSize(qreal width, qreal height) {

}

void Map::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(painter);
    Q_UNUSED(option);
    Q_UNUSED(widget);
}
