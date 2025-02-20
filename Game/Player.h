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
    explicit Player(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent = nullptr);

    void setPosition(QPointF position);
    QPointF getPosition();

    qreal getDeltaX() { return deltaX; }
    qreal getDeltaY() { return deltaY; }

    void setPlayerTextures(const QMap<Direction, QVector<QPixmap>>& textures);

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    qreal deltaX;
    qreal deltaY;

    Direction direction;

    qreal animeFrame;
    QMap<Direction, QVector<QPixmap>> sprites;
};

#endif // PLAYER_H
