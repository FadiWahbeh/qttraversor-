#ifndef TEXT_H
#define TEXT_H

#include <QGraphicsTextItem>
#include <QFont>

class Text : public QGraphicsTextItem {
public:
    Text(const QString &text, qreal x, qreal y, int fontSize, QGraphicsItem *parent = nullptr);

    void setText(const QString &text);
    void setFontSize(int fontSize);
    void setFontFamily(const QString &fontFamily);
    void setTextColor(const QColor &color);
    void setBold(bool bold);
    void setTextPos(int x, int y);
};

#endif // TEXT_H
