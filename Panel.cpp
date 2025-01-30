#include "Panel.h"

Panel::Panel(qreal x, qreal y, qreal width, qreal height, const QColor &color, QGraphicsItem *parent)
    : QGraphicsRectItem(x, y, width, height, parent), brush(color) {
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
        brush.setTexture(texture);
        setBrush(brush);
    }
}
