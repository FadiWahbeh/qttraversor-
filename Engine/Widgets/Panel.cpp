#include "Panel.h"

#include <QPainter>

Panel::Panel(qreal x, qreal y, qreal width, qreal height, const QColor &color, QGraphicsItem *parent)
    : QGraphicsRectItem(x, y, width, height, parent), brush(color), cornerRadius(5) {
    setBrush(brush);
}

void Panel::setColor(const QColor &color) {
    brush.setColor(color);
    brush.setStyle(Qt::SolidPattern);
    setBrush(brush);
}

void Panel::setTexture(const QString &texturePath) {
    QPixmap texture(texturePath);
    if (!texture.isNull()) {
        texture = new QPixmap(texture->scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        brush.setTexture(texture);
        setBrush(brush);
    }
}

void Panel::setCornerRadius(qreal radius) {
    cornerRadius = radius;
    update();
}

void Panel::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QPainterPath path;
    path.addRoundedRect(rect(), cornerRadius, cornerRadius);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setBrush(brush);
    painter->setPen(Qt::NoPen);
    painter->drawPath(path);
}
