#include "Player.h"

#include <QPainter>
#include <QDebug>

Player::Player(int x, int y, int width, int height, QGraphicsItem *parent) : QGraphicsRectItem(0, 0, width, height, parent), deltaX(width), deltaY(height) {
    setPos(x, y);
    texture = QPixmap(":/textures/player.png");
}

void Player::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QRect textureRect = rect().toRect();
    painter->drawPixmap(textureRect, texture);
}

void Player::move(int x_value, int y_value) {
    setX(x() + (x_value * deltaX));
    setY(y() + (y_value * deltaY));
}

void Player::setPosition(const QPointF& position) {
    setPos(position);
}

const QPointF& Player::getPosition() {
    return QPointF(x(), y());
}
