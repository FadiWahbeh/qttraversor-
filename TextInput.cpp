#include "TextInput.h"

#include <QBrush>
#include <QPen>
#include <QFont>
#include <QGraphicsSceneMouseEvent>

TextInput::TextInput(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent)
    : QGraphicsRectItem(x, y, width, height, parent), isActive(false) {
    setFlag(QGraphicsItem::ItemIsFocusable);

    setBrush(QBrush(Qt::white));
    setPen(QPen(Qt::black, 2));

    textItem = new QGraphicsTextItem(this);
    textItem->setDefaultTextColor(Qt::black);
    textItem->setFont(QFont("Arial", 14));
    textItem->setPos(rect().x() + 5, rect().y() + 5);
}

void TextInput::keyPressEvent(QKeyEvent *event) {
    if (!isActive) return;

    QString text = textItem->toPlainText();

    if (event->key() == Qt::Key_Backspace) {
        text.chop(1);
    } else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        isActive = false;
        clearFocus();
    } else {
        text += event->text();
    }

    textItem->setPlainText(text);
    emit textChanged(text);
}

void TextInput::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    qDebug() << "Texte actuel:" << getText();
    isActive = true;
    setFocus();
    QGraphicsRectItem::mousePressEvent(event);
}

QString TextInput::getText() const {
    return textItem->toPlainText();
}

void TextInput::setText(const QString &text) {
    textItem->setPlainText(text);
    emit textChanged(text);
}
