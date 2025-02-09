#ifndef BUTTON_H
#define BUTTON_H

#include <QPixmap>
#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QBrush>
#include <QFont>
#include <QObject>
#include <QString>

class Button : public QObject, public QGraphicsRectItem
{
    Q_OBJECT

public:
    explicit Button(const QString &text, qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent = nullptr);

    void setText(const QString &text);
    void setColors(const QColor &bgColor, const QColor &hoverColor, const QColor &textColor);
    void setTexture(const QString &bgTexturePath, const QString &hoverTexturePath, const QString &pressedTexturePath);

    void setCornerRadius(qreal radius);

    void setButtonPos(qreal x, qreal y);
    void setButtonSize(qreal width, qreal height);

signals:
    void clicked();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    QString buttonText;

    QColor backgroundColor;
    QColor hoverColor;
    QColor textColor;

    QBrush brush;

    qreal cornerRadius;

    QPixmap bgTexture;
    QPixmap hoverTexture;
    QPixmap pressedTexture;
};

#endif // BUTTON_H
