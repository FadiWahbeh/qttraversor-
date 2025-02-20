#include "Player.h"

#include <QPainter>
#include <QDebug>

Player::Player(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent) : QGraphicsRectItem(0, 0, width, height, parent), deltaX(width), deltaY(height), direction(DOWN), animeFrame(0) {
    setX(x * width);
    setY(y * height);
}

void Player::setPlayerTextures(const QMap<Direction, QVector<QPixmap>>& textures) {
    sprites = textures;
}

void Player::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QRect textureRect = rect().toRect();
    painter->drawPixmap(textureRect, sprites[direction].at(animeFrame));
}

void Player::setPosition(QPointF position) {
    QPointF lastPos = getPosition();
    QPointF newPos = position;

    if (newPos.x() > lastPos.x()) {
        if (direction == RIGHT) {
            animeFrame++;

            if (animeFrame > sprites[direction].size() - 1) {
                animeFrame = 0;
            }
        } else {
            animeFrame = 0;
        }

        direction = RIGHT;
    } else if (newPos.x() < lastPos.x()) {
        if (direction == LEFT) {
            animeFrame++;

            if (animeFrame > sprites[direction].size() - 1) {
                animeFrame = 0;
            }
        } else {
            animeFrame = 0;
        }

        direction = LEFT;
    }

    if (newPos.y() > lastPos.y()) {
        if (direction == DOWN) {
            animeFrame++;

            if (animeFrame > sprites[direction].size() - 1) {
                animeFrame = 0;
            }
        } else {
            animeFrame = 0;
        }

        direction = DOWN;
    } else if (newPos.y() < lastPos.y()) {
        if (direction == UP) {
            animeFrame++;

            if (animeFrame > sprites[direction].size() - 1) {
                animeFrame = 0;
            }
        } else {
            animeFrame = 0;
        }

        direction = UP;
    }

    setPos(QPointF(position.x() * deltaX, position.y() * deltaY));
}

QPointF Player::getPosition() {
    return QPointF(x() / deltaX, y() / deltaY);
}
