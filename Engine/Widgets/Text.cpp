#include "Text.h"

Text::Text(const QString &text, qreal x, qreal y, int fontSize, QGraphicsItem *parent)
    : QGraphicsTextItem(text, parent) {
    setDefaultTextColor(Qt::white);
    setFont(QFont("Arial", fontSize));
    setPos(x, y);
}

void Text::setText(const QString &text) {
    setPlainText(text);
}

void Text::setFontSize(int fontSize) {
    QFont font = this->font();
    font.setPointSize(fontSize);
    setFont(font);
}

