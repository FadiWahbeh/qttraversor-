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

class Player : public QObject, public QGraphicsRectItem {
    Q_OBJECT
public:
    explicit Player(int x, int y, int width, int height, QGraphicsItem *parent = nullptr);

    void move(int x_value, int y_value);

    void setPosition(const QPointF& position);
    const QPointF& getPosition();

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    int deltaX;
    int deltaY;

    QPixmap texture;
};

#endif // PLAYER_H
