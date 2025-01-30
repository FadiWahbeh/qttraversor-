#include "Button.h"

Button::Button(const QString &text, qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent)
    : QGraphicsRectItem(0, 0, width, height, parent), backgroundColor(Qt::blue), hoverColor(Qt::darkBlue), textColor(Qt::white) {
    setPos(x, y);
    textItem = new QGraphicsTextItem(text, this);
    QFont font("Arial", 14);
    textItem->setFont(font);
    textItem->setDefaultTextColor(textColor);

    QRectF textRect = textItem->boundingRect();
    textItem->setPos((rect().width() - textRect.width()) / 2, (rect().height() - textRect.height()) / 2);

    setColors(backgroundColor, hoverColor, textColor);
    setBrush(QBrush(backgroundColor));

    setAcceptHoverEvents(true);
}

void Button::setText(const QString &text) {
    textItem->setPlainText(text);
    QRectF textRect = textItem->boundingRect();
    textItem->setPos((rect().width() - textRect.width()) / 2, (rect().height() - textRect.height()) / 2);
}

void Button::setColors(const QColor &bgColor, const QColor &hoverColor, const QColor &textColor) {
    this->backgroundColor = bgColor;
    this->hoverColor = hoverColor;
    this->textColor = textColor;
    textItem->setDefaultTextColor(textColor);
    update();
}

void Button::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    setBrush(QBrush(hoverColor.darker(120)));
    emit clicked();
    QGraphicsRectItem::mousePressEvent(event);
}

void Button::mouseReleaseEvent(QGraphicsSceneMouseEvent *event) {
    setBrush(QBrush(backgroundColor));
    //emit clicked();
    QGraphicsRectItem::mouseReleaseEvent(event);
}

void Button::hoverEnterEvent(QGraphicsSceneHoverEvent *event) {
    setBrush(QBrush(hoverColor));
    QGraphicsRectItem::hoverEnterEvent(event);
}

void Button::hoverLeaveEvent(QGraphicsSceneHoverEvent *event) {
    setBrush(QBrush(backgroundColor));
    QGraphicsRectItem::hoverLeaveEvent(event);
}
