#ifndef PANEL_H
#define PANEL_H

#include <QGraphicsRectItem>
#include <QBrush>
#include <QPixmap>

class Panel : public QGraphicsRectItem {
public:
    Panel(qreal x, qreal y, qreal width, qreal height, const QColor &color = Qt::gray, QGraphicsItem *parent = nullptr);

    void setColor(const QColor &color);
    void setTexture(const QString &texturePath);

private:
    QBrush brush;
};

#endif // PANEL_H
