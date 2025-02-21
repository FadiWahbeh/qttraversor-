#ifndef HUD_H
#define HUD_H

#include <QGraphicsItem>
#include <QGraphicsTextItem>

class HUD : public QGraphicsItem {
public:
    HUD(int lives, int totalKeys, QGraphicsItem* parent = nullptr);

    void loseLife();
    void collectKey();

    QRectF boundingRect() const override;

    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

private:
    //void updateKeysText();

    int m_lives;
    int m_totalKeys;
    int m_keysCollected;

    QPixmap m_heartTexture;
    QPixmap m_keyTexture;

    //QGraphicsTextItem* m_keysTextItem;
};

#endif // HUD_H
