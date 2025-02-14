#ifndef TEXTINPUT_H
#define TEXTINPUT_H

#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QKeyEvent>
#include <QObject>
#include <QBrush>

class TextInput : public QObject, public QGraphicsRectItem
{
    Q_OBJECT

public:
    TextInput(qreal x, qreal y, qreal width, qreal height, const QString& placeholderText = "....", QGraphicsItem *parent = nullptr);

    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

    QString getText() const;
    void setText(const QString &text);

    void setCornerRadius(qreal radius);

    void setTextInputPos(qreal x, qreal y);
    void setTextInputSize(qreal width, qreal height);

signals:
    void textChanged(const QString &text);

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    void updateTextPosition();

private:
    QGraphicsTextItem *textItem;
    bool isActive;

    QBrush brush;

    QString placeholderText;

    qreal cornerRadius;
};

#endif // TEXTINPUT_H
