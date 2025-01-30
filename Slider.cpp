#include "Slider.h"
#include <QGraphicsSceneMouseEvent>
#include <QBrush>
#include <QPen>

Slider::Slider(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent)
    : QGraphicsRectItem(x, y, width, height, parent), value(0.5) {

    setBrush(QBrush(Qt::gray));
    setPen(QPen(Qt::NoPen));

    minX = x;
    maxX = x + width;

    handle = new QGraphicsRectItem(0, 0, height, height, this);
    handle->setBrush(QBrush(Qt::blue));
    handle->setPos(x + width / 2 - height / 2, y);
}

void Slider::setValue(qreal newValue) {
    value = qBound(0.0, newValue, 1.0);
    qreal newX = minX + value * (maxX - minX);
    handle->setX(newX - handle->rect().width() / 2);
    emit valueChanged(value);
}

void Slider::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (handle->contains(event->pos())) {
        handle->setBrush(QBrush(Qt::darkBlue));
    }
}

void Slider::mouseMoveEvent(QGraphicsSceneMouseEvent *event) {
    qreal newX = event->scenePos().x();
    newX = qBound(minX, newX, maxX);
    setValue((newX - minX) / (maxX - minX));
}
