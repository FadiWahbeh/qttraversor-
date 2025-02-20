#ifndef PLAYER_H
#define PLAYER_H

#include <QPixmap>
#include <QGraphicsRectItem>
#include <QKeyEvent>

#include <QObject>
#include <QGraphicsRectItem>
#include <QKeyEvent>
#include <QTimer>
#include <QSet>
#include <QMap>
#include <QVector>

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Player : public QObject, public QGraphicsRectItem {
    Q_OBJECT

public:
    explicit Player(int x, int y, int width, int height, QGraphicsItem *parent = nullptr);

    void setPosition(QPointF position);
    QPointF getPosition();

    int getDeltaX() { return deltaX; }
    int getDeltaY() { return deltaY; }

    void setPlayerTextures(const QMap<Direction, QVector<QPixmap>>& textures);

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    int deltaX;
    int deltaY;

    Direction direction;

    int animeFrame;
    QMap<Direction, QVector<QPixmap>> sprites;
};

#endif // PLAYER_H
