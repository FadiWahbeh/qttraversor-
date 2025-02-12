#ifndef LEVEL_H
#define LEVEL_H

#include <QGraphicsItem>
#include <QPixmap>
#include <QVector>

class Level : public QGraphicsItem {
public:
    Level(const QString &filePath, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    int getCellWidth() { return cellWidth; }
    int getCellHeight() { return cellHeight; }

private:
    void loadLevel(const QString &filePath);

    QVector<QVector<int>> tileData;
    QVector<QPixmap> textures;

    int rows;
    int cols;

    int cellWidth;
    int cellHeight;
};

#endif // LEVEL_H
