#ifndef DROPDOWNMENU_H
#define DROPDOWNMENU_H

#include <QGraphicsItem>
#include <QObject>
#include <QPainter>

class DropdownMenu : public QObject, public QGraphicsItem {
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)

public:
    DropdownMenu(qreal x, qreal y, qreal width, qreal height, const QStringList &options, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

signals:
    void optionSelected(const QString &option);

private:
    void toggleMenu();
    int getOptionIndexAt(const QPointF &pos) const;

    QRectF buttonRect;
    QVector<QRectF> optionRects;
    QStringList options;
    bool menuOpen;
    QString selectedOption;
};

#endif // DROPDOWNMENU_H
