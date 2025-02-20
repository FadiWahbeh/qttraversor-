#ifndef MINIMAP_H
#define MINIMAP_H

#include <QGraphicsItem>
#include <QVector>
#include <QPoint>

class MiniMap : public QGraphicsItem {
public:
    MiniMap(QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void loadMap(const QVector<QVector<int>> &collisionData, QPoint bossPosition, QPoint shopPosition, QPoint treasurePosition);
    void updateMiniMap(QPoint playerPosition);

    int getMiniMapSize() { return m_miniMapSize; }

private:
    QVector<QVector<int>> m_collisionData;

    QPoint m_playerPos;

    QPoint m_bossPosition;
    QPoint m_shopPosition;
    QPoint m_treasurePosition;

    qreal m_offset;

    qreal m_mapWidth;
    qreal m_mapHeight;
    qreal m_miniMapSize;
};

#endif // MINIMAP_H
