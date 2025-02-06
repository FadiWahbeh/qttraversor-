#ifndef CHECKBOX_H
#define CHECKBOX_H

#include <QGraphicsRectItem>
#include <QObject>
#include <QPainter>

class Checkbox : public QObject, public QGraphicsRectItem {
    Q_OBJECT

public:
    Checkbox(qreal width, qreal height, qreal x, qreal y, QGraphicsItem *parent = nullptr);
    bool isChecked() const;

signals:
    void toggled(bool checked);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    bool checked;
};

#endif // CHECKBOX_H
