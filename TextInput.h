#ifndef TEXTINPUT_H
#define TEXTINPUT_H

#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QKeyEvent>
#include <QObject>

class TextInput : public QObject, public QGraphicsRectItem
{
    Q_OBJECT

public:
    TextInput(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent = nullptr);

    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

    QString getText() const;
    void setText(const QString &text);

signals:
    void textChanged(const QString &text);

private:
    QGraphicsTextItem *textItem;
    bool isActive;
};

#endif // TEXTINPUT_H
