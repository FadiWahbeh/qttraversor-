#ifndef MINIMAP_H
#define MINIMAP_H

#include <QGraphicsItem>
#include <QVector>
#include <QPoint>

class MiniMap : public QGraphicsItem {
public:
    MiniMap(int x, int y, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void loadMap(const QVector<QVector<int>> &tileData);
    void updateMiniMap(QPoint playerPosition, QPoint miniMapPosition);

private:
    QVector<QVector<int>> m_tileData;

    QPoint m_playerPos;

    int m_mapWidth;
    int m_mapHeight;
    int m_miniMapSize = 150;
};

#endif // MINIMAP_H
