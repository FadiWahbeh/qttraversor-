#include "Player.h"

#include "widget.h"

#include <QDebug>

Player::Player(int x, int y, int width, int height, QGraphicsItem *parent) : QGraphicsRectItem(0, 0, width, height, parent), deltaX(width), deltaY(height) {
    setPos(x, y);
    setFlag(QGraphicsItem::ItemIsFocusable);
    setFocus();

    texture = QPixmap(":/textures/player.png");

    moveTimer = new QTimer(this);
    connect(moveTimer, &QTimer::timeout, this, &Player::move);
    moveTimer->start(60);
}

void Player::keyPressEvent(QKeyEvent *event) {
    keysPressed.insert(event->key());
}

void Player::keyReleaseEvent(QKeyEvent *event) {
    keysPressed.remove(event->key());
}

void Player::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QRect textureRect = rect().toRect();
    painter->drawPixmap(textureRect, texture);
}

void Player::move() {
    if (keysPressed.contains(Qt::Key_Left)) {
        setX(x() - deltaX);
    }
    if (keysPressed.contains(Qt::Key_Right)) {
        setX(x() + deltaX);
    }
    if (keysPressed.contains(Qt::Key_Up)) {
        setY(y() - deltaY);
    }
    if (keysPressed.contains(Qt::Key_Down)) {
        setY(y() + deltaY);
    }
    if (keysPressed.contains(Qt::Key_Escape)) {
        Widget::sceneData.menuManager->enableOverlay("PauseMenu");
    }
    if (keysPressed.contains(Qt::Key_F)) {
        Widget::sceneData.menuManager->disableOverlay();
    }
}
