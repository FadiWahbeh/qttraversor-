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

    void loadMap(const QVector<QVector<int>> &collisionData, QVector<QPoint> treasureData, QPoint bossPosition);
    void updateMiniMap(QPoint playerPosition);

    int getMiniMapSize() { return m_miniMapSize; }

private:
    QVector<QVector<int>> m_collisionData;
    QVector<QPoint> m_treasureData;

    QPoint m_playerPos;
    QPoint m_bossPosition;

    qreal m_offset;

    qreal m_mapWidth;
    qreal m_mapHeight;
    qreal m_miniMapSize;
};

#endif // MINIMAP_H
