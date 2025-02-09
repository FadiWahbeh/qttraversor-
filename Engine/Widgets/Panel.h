#ifndef PANEL_H
#define PANEL_H

#include <QGraphicsRectItem>
#include <QBrush>
#include <QPixmap>
#include <QObject>

class Panel : public QObject, public QGraphicsRectItem {
    Q_OBJECT
    Q_PROPERTY(qreal customOpacity READ customOpacity WRITE setCustomOpacity NOTIFY opacityChanged)

public:
    Panel(qreal x, qreal y, qreal width, qreal height, const QColor &color = Qt::gray, QGraphicsItem *parent = nullptr);

    void setColor(const QColor &color);
    void setTexture(const QString &texturePath);

    void setPanelPos(qreal x, qreal y);
    void setPanelSize(qreal width, qreal height);

    void setCornerRadius(qreal radius);

    qreal customOpacity() const { return m_opacity; }
    void setCustomOpacity(qreal opacity);

signals:
    void opacityChanged();

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    QBrush brush;
    QPixmap texture;
    qreal cornerRadius;
    qreal m_opacity;
};

#endif // PANEL_H
