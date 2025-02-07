#include "Checkbox.h"
#include <QGraphicsSceneMouseEvent>

Checkbox::Checkbox(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent)
    : QGraphicsRectItem(parent), checked(false) {
    setPos(x, y);
    setRect(0, 0, width, height);
}

void Checkbox::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(Qt::white);
    painter->drawRect(rect());

    if (checked) {
        qreal centerX = rect().center().x();
        qreal centerY = rect().center().y();
        painter->setPen(QPen(Qt::black, rect().height() / 2));
        painter->drawPoint(centerX, centerY);
    }

    painter->setPen(Qt::black);
    painter->setFont(QFont("Arial", 14));
}

bool Checkbox::isChecked() const {
    return checked;
}

void Checkbox::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (rect().contains(event->pos())) {
        checked = !checked;
        emit toggled(checked);
        update();
    }
}
