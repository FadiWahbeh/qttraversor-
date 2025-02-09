#ifndef CHECKBOX_H
#define CHECKBOX_H

#include <QGraphicsRectItem>
#include <QObject>
#include <QBrush>
#include <QPainter>

class Checkbox : public QObject, public QGraphicsRectItem {
    Q_OBJECT

public:
    Checkbox(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent = nullptr);
    bool isChecked() const;

    void setTexture(const QString &checkboxTexturePath, const QString &activeCheckboxTexturePath);

    void setCheckboxPos(qreal x, qreal y);
    void setCheckboxSize(qreal width, qreal height);

signals:
    void toggled(bool checked);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    bool checked;

    QBrush brush;

    QPixmap checkboxTexture;
    QPixmap activeCheckboxTexture;
};

#endif // CHECKBOX_H
