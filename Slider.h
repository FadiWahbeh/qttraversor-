#ifndef SLIDER_H
#define SLIDER_H

#include <QGraphicsRectItem>
#include <QObject>
#include <QBrush>

class Slider : public QObject, public QGraphicsRectItem {
    Q_OBJECT

public:
    Slider(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent = nullptr);

    void setCornerRadius(qreal radius);

    qreal getValue() const; // Renvoie la valeur normalisée entre 0 et 1

signals:
    void valueChanged(qreal newValue);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    qreal handleX;       // Position du curseur
    qreal cornerRadius;  // Rayon des coins
    qreal minX, maxX;    // Limites de déplacement du curseur
    qreal value;         // Valeur entre 0 et 1

    void updateHandlePosition(); // Mise à jour de la position du curseur
};

#endif // SLIDER_H
