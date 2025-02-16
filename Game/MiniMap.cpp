#include "MiniMap.h"
#include <QPainter>

MiniMap::MiniMap(int x, int y, QGraphicsItem *parent) : QGraphicsItem(parent), m_tileData({{}}), m_playerPos(QPoint(0, 0)), m_mapWidth(0), m_mapHeight(0)
{
    setPos(x, y);
}

QRectF MiniMap::boundingRect() const {
    return QRectF(0, 0, m_miniMapSize + 5, m_miniMapSize + 5);
}

void MiniMap::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(Qt::NoPen);

    float cellWidth = std::round(float(m_miniMapSize) / m_mapWidth);
    float cellHeight = std::round(float(m_miniMapSize) / m_mapHeight);

    for (int row = 0; row < m_tileData.size(); ++row) {
        for (int col = 0; col < m_tileData[row].size(); ++col) {
            if (m_tileData[row][col] == 0) {
                painter->setBrush(Qt::gray);
            } else {
                painter->setBrush(Qt::black);
            }
            painter->drawRect(int(col * cellWidth), int(row * cellHeight), cellWidth, cellHeight);
        }
    }

    painter->setBrush(Qt::red);
    float playerX = m_playerPos.x() * cellWidth;
    float playerY = m_playerPos.y() * cellHeight;
    painter->drawEllipse(QPointF(playerX, playerY), cellWidth, cellHeight);
}

void MiniMap::loadMap(const QVector<QVector<int>> &tileData) {
    m_tileData = tileData;
    m_mapWidth = tileData.size() - 1;
    m_mapHeight = tileData[0].size() - 1;
}

void MiniMap::updateMiniMap(QPoint playerPosition, QPoint miniMapPosition) {
    m_playerPos = playerPosition;
    setPos(miniMapPosition.x(), miniMapPosition.y());
    update();
}
