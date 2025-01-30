#ifndef PANEL_H
#define PANEL_H

#include <QGraphicsRectItem>
#include <QBrush>
#include <QPixmap>
#include <QObject>

class Panel : public QObject, public QGraphicsRectItem {
    Q_OBJECT

public:
    Panel(qreal x, qreal y, qreal width, qreal height, const QColor &color = Qt::gray, QGraphicsItem *parent = nullptr);

    void setColor(const QColor &color);
    void setTexture(const QString &texturePath);

private:
    QBrush brush;
};

#endif // PANEL_H
