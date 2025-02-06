#ifndef TEXT_H
#define TEXT_H

#include <QGraphicsTextItem>
#include <QFont>

class Text : public QGraphicsTextItem {
public:
    Text(const QString &text, qreal x, qreal y, int fontSize, QGraphicsItem *parent = nullptr);

    void setText(const QString &text);
    void setFontSize(int fontSize);
};

#endif // TEXT_H
