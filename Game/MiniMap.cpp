#include "MiniMap.h"

#include <QPainter>

#include "widget.h"

MiniMap::MiniMap(QGraphicsItem *parent) : QGraphicsItem(parent), m_collisionData({{}}), m_playerPos(QPoint(0, 0)), m_offset(20), m_mapWidth(0), m_mapHeight(0), m_miniMapSize(240) {
    QPointF topLeft = Widget::sceneData.view->mapToScene(Widget::sceneData.view->viewport()->rect().topLeft());
    float offsetX = topLeft.x() + Widget::sceneData.width - m_miniMapSize - m_offset;
    float offsetY = topLeft.y() + m_offset;
    setPos(offsetX, offsetY);

    setZValue(100);
}

QRectF MiniMap::boundingRect() const {
    return QRectF(0, 0, m_miniMapSize, m_miniMapSize);
}

void MiniMap::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(Qt::NoPen);

    float cellWidth = std::round(static_cast<float>(m_miniMapSize) / static_cast<float>(m_mapWidth + 1));
    float cellHeight = std::round(static_cast<float>(m_miniMapSize) / static_cast<float>(m_mapHeight + 1));

    for (int row = 0; row < m_mapHeight; ++row) {
        for (int col = 0; col < m_mapWidth; ++col) {
            if (m_collisionData[row][col] == 0) {
                painter->setBrush(Qt::gray);
            } else {
                painter->setBrush(Qt::black);
            }
            painter->drawRect(int(col * cellWidth), int(row * cellHeight), cellWidth, cellHeight);
        }
    }

    painter->setBrush(Qt::red);
    float playerX = m_playerPos.x() * cellWidth + cellWidth/2;
    float playerY = m_playerPos.y() * cellHeight + cellHeight/2;
    painter->drawEllipse(QPointF(playerX, playerY), cellWidth, cellHeight);

    painter->setBrush(Qt::red);
    float bossX = m_bossPosition.x() * cellWidth + cellWidth/2;
    float bossY = m_bossPosition.y() * cellHeight + cellHeight/2;
    painter->drawEllipse(QPointF(bossX, bossY), cellWidth, cellHeight);

    painter->setBrush(Qt::green);
    float shopX = m_shopPosition.x() * cellWidth + cellWidth/2;
    float shopY = m_shopPosition.y() * cellHeight + cellHeight/2;
    painter->drawEllipse(QPointF(shopX, shopY), cellWidth, cellHeight);

    painter->setBrush(Qt::yellow);
    float treasureX = m_treasurePosition.x() * cellWidth + cellWidth/2;
    float treasureY = m_treasurePosition.y() * cellHeight + cellHeight/2;
    painter->drawEllipse(QPointF(treasureX, treasureY), cellWidth, cellHeight);
}

void MiniMap::loadMap(const QVector<QVector<int>> &collisionData, QPoint bossPosition, QPoint shopPosition, QPoint treasurePosition) {
    prepareGeometryChange();
    m_collisionData = collisionData;
    m_mapWidth = m_collisionData.size();
    m_mapHeight = m_collisionData[0].size();

    m_bossPosition = bossPosition;
    m_shopPosition = shopPosition;
    m_treasurePosition = treasurePosition;
}

void MiniMap::updateMiniMap(QPoint playerPosition) {
    prepareGeometryChange();

    m_playerPos = playerPosition;

    QPointF topLeft = Widget::sceneData.view->mapToScene(Widget::sceneData.view->viewport()->rect().topLeft());
    float offsetX = topLeft.x() + Widget::sceneData.width - m_miniMapSize - m_offset;
    float offsetY = topLeft.y() + m_offset;
    setPos(offsetX, offsetY);
    update();
}
