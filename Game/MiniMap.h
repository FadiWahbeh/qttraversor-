#ifndef MINIMAP_H
#define MINIMAP_H

#include <QGraphicsItem>
#include <QVector>
#include <QPoint>

class MiniMap : public QGraphicsItem {
public:
    MiniMap(int x, int y, const QVector<QVector<int>> &tileData, int mapWidth, int mapHeight, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void updateMiniMap(QPoint playerPosition, QPoint miniMapPosition);

private:
    const QVector<QVector<int>> &tileData;
    QPoint playerPos;
    int mapWidth;
    int mapHeight;
    int miniMapSize = 150;
};

#endif // MINIMAP_H
