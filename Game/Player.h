#ifndef PLAYER_H
#define PLAYER_H

#include <QPixmap>
#include <QGraphicsRectItem>
#include <QKeyEvent>

#include <QObject>
#include <QGraphicsRectItem>
#include <QKeyEvent>
#include <QTimer>
#include <QSet>

class Player : public QObject, public QGraphicsRectItem {
    Q_OBJECT
public:
    explicit Player(int x, int y, int width, int height, QGraphicsItem *parent = nullptr);

    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private slots:
    void move();

private:
    QTimer *moveTimer;
    QSet<int> keysPressed;

    int deltaX;
    int deltaY;

    QPixmap texture;
};

#endif // PLAYER_H
