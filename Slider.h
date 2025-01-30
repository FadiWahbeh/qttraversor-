#ifndef SLIDER_H
#define SLIDER_H

#include <QGraphicsRectItem>
#include <QObject>

class Slider : public QObject, public QGraphicsRectItem {
    Q_OBJECT
public:
    Slider(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent = nullptr);

    qreal getValue() const { return value; }
    void setValue(qreal newValue);

signals:
    void valueChanged(qreal newValue);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;

private:
    qreal value;
    QGraphicsRectItem *handle;
    qreal minX, maxX;
};

#endif // SLIDER_H
