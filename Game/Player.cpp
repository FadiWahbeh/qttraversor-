#include "Player.h"

#include "widget.h"

#include <QDebug>

Player::Player(int x, int y, int width, int height, QGraphicsItem *parent) : QGraphicsRectItem(0, 0, 30, 30, parent) {
    setFlag(QGraphicsItem::ItemIsFocusable);
    setFocus();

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

void Player::move() {
    if (keysPressed.contains(Qt::Key_Left)) {
        setX(x() - 32);
    }
    if (keysPressed.contains(Qt::Key_Right)) {
        setX(x() + 32);
    }
    if (keysPressed.contains(Qt::Key_Up)) {
        setY(y() - 32);
    }
    if (keysPressed.contains(Qt::Key_Down)) {
        setY(y() + 32);
    }
    if (keysPressed.contains(Qt::Key_Escape)) {
        Widget::sceneData.menuManager->enableOverlay("PauseMenu");
    }
    if (keysPressed.contains(Qt::Key_F)) {
        Widget::sceneData.menuManager->disableOverlay();
    }
}
