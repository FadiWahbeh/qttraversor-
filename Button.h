#ifndef BUTTON_H
#define BUTTON_H

#include <QPixmap>
#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QBrush>
#include <QFont>
#include <QObject>
#include <QGraphicsTextItem>
#include <QString>

class Button : public QObject, public QGraphicsRectItem
{
    Q_OBJECT

public:
    explicit Button(const QString &text, qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent = nullptr);

    void setText(const QString &text);
    void setColors(const QColor &bgColor, const QColor &hoverColor, const QColor &textColor);
    void setTexture(const QString &texturePath);

    void setCornerRadius(qreal radius);

signals:
    void clicked();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    QGraphicsTextItem *textItem;

    QColor backgroundColor;
    QColor hoverColor;
    QColor textColor;

    QBrush brush;

    qreal cornerRadius;
};

#endif // BUTTON_H

/*
            QPixmap tex(path);
            QBrush brush(tex);
            brush.setTransform(QTransform().scale(button_rect->rect().width() / tex.width(), button_rect->rect().height() / tex.height()));
            button_rect->setBrush(brush);
*/
