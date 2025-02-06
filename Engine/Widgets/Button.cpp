#include "Button.h"

#include <QPainter>

Button::Button(const QString &text, qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent)
    : QGraphicsRectItem(0, 0, width, height, parent), backgroundColor(Qt::blue), hoverColor(Qt::darkBlue), textColor(Qt::white), brush(Qt::blue), cornerRadius(5) {
    setPos(x, y);
    textItem = new QGraphicsTextItem(text, this);
    QFont font("Arial", 14);
    textItem->setFont(font);
    textItem->setDefaultTextColor(textColor);

    QRectF textRect = textItem->boundingRect();
    textItem->setPos((rect().width() - textRect.width()) / 2, (rect().height() - textRect.height()) / 2);

    setColors(backgroundColor, hoverColor, textColor);
    brush.setColor(backgroundColor);
    setBrush(brush);

    setAcceptHoverEvents(true);
    setAcceptedMouseButtons(Qt::AllButtons);
    setFlag(QGraphicsItem::ItemIsSelectable);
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
    brush.setColor(backgroundColor);
    textItem->setDefaultTextColor(textColor);
    update();
}

void Button::setTexture(const QString &bgTexturePath, const QString &hoverTexturePath, const QString &pressedTexturePath) {
    bgTexture = new QPixmap(bgTexturePath);
    if (!bgTexture->isNull()) {
        bgTexture = new QPixmap(bgTexture->scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        brush.setTexture(*bgTexture);
    }

    hoverTexture = new QPixmap(hoverTexturePath);
    if (!hoverTexture->isNull()) {
        hoverTexture = new QPixmap(hoverTexture->scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    }

    pressedTexture = new QPixmap(pressedTexturePath);
    if (!pressedTexture->isNull()) {
        pressedTexture = new QPixmap(pressedTexture->scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    }
}

void Button::setCornerRadius(qreal radius) {
    cornerRadius = radius;
    update();
}

void Button::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QPainterPath path;
    path.addRoundedRect(rect(), cornerRadius, cornerRadius);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setBrush(brush);
    painter->setPen(Qt::NoPen);
    painter->drawPath(path);
}

void Button::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (!pressedTexture->isNull()) {
        brush.setTexture(*pressedTexture);
    }
    brush.setColor(hoverColor.darker(120));
    setBrush(brush);
    emit clicked();
    QGraphicsRectItem::mousePressEvent(event);
}

void Button::mouseReleaseEvent(QGraphicsSceneMouseEvent *event) {
    if (!bgTexture->isNull()) {
        brush.setTexture(*bgTexture);
    }
    brush.setColor(backgroundColor);
    setBrush(brush);
    QGraphicsRectItem::mouseReleaseEvent(event);
}

void Button::hoverEnterEvent(QGraphicsSceneHoverEvent *event) {
    if (!hoverTexture->isNull()) {
        brush.setTexture(*hoverTexture);
    }
    brush.setColor(hoverColor);
    setBrush(brush);
    QGraphicsRectItem::hoverEnterEvent(event);
}

void Button::hoverLeaveEvent(QGraphicsSceneHoverEvent *event) {
    if (!bgTexture->isNull()) {
        brush.setTexture(*bgTexture);
    }
    brush.setColor(backgroundColor);
    setBrush(brush);
    QGraphicsRectItem::hoverLeaveEvent(event);
}
