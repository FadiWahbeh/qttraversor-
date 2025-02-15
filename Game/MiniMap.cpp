#include "MiniMap.h"
#include <QPainter>

MiniMap::MiniMap(int x, int y, const QVector<QVector<int>> &tileData, int mapWidth, int mapHeight, QGraphicsItem *parent) : QGraphicsItem(parent), tileData(tileData), playerPos(QPoint(0, 0)), mapWidth(mapWidth), mapHeight(mapHeight)
{
    setPos(x, y);
}

QRectF MiniMap::boundingRect() const {
    return QRectF(0, 0, miniMapSize + 5, miniMapSize + 5);
    //return QRectF(0, 0, 0, 0);
}

void MiniMap::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    //Q_UNUSED(painter);
    Q_UNUSED(widget);
    Q_UNUSED(widget);

    painter->setPen(Qt::NoPen);

    float cellWidth = std::round(float(miniMapSize) / mapWidth);
    float cellHeight = std::round(float(miniMapSize) / mapHeight);

    for (int row = 0; row < tileData.size(); ++row) {
        for (int col = 0; col < tileData[row].size(); ++col) {
            if (tileData[row][col] == 0) {
                painter->setBrush(Qt::gray);
            } else {
                painter->setBrush(Qt::black);
            }
            painter->drawRect(int(col * cellWidth), int(row * cellHeight), cellWidth, cellHeight);
        }
    }

    painter->setBrush(Qt::red);
    float playerX = playerPos.x() * cellWidth;
    float playerY = playerPos.y() * cellHeight;
    painter->drawEllipse(QPointF(playerX, playerY), cellWidth, cellHeight);
}

void MiniMap::updateMiniMap(QPoint playerPosition, QPoint miniMapPosition) {
    playerPos = playerPosition;
    setPos(miniMapPosition.x(), miniMapPosition.y());
    update();
}
