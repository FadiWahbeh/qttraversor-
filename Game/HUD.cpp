#include "HUD.h"

#include <QFont>
#include <QString>

#include "widget.h"

HUD::HUD(int lives, int totalKeys, QGraphicsItem* parent) : QGraphicsItem(parent), m_lives(lives), m_totalKeys(totalKeys), m_keysCollected(0) {
    setPos(0, 0);

    m_heartTexture = QPixmap(":/textures/collectables/heart.png").scaled(QRectF(0, 0, 200, 200).size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    m_keyTexture = QPixmap(":/textures/collectables/key.png").scaled(QRectF(0, 0, 200, 200).size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);

    //m_keysTextItem = new QGraphicsTextItem();
    //m_keysTextItem->setFont(QFont("Arial", 20));

    //Widget::sceneData.scene->addItem(m_keysTextItem);

    //updateKeysText();
}

void HUD::loseLife() {
    if (m_lives > 0) {
        m_lives--;
        QGraphicsItem::update();
    }
}

void HUD::collectKey() {
    m_keysCollected++;

    //updateKeysText();
}

QRectF HUD::boundingRect() const {
    return QRectF(0, 0, 200, 50);
}

void HUD::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QPointF topLeft = Widget::sceneData.view->mapToScene(Widget::sceneData.view->viewport()->rect().topLeft());
    float offsetX = topLeft.x();
    float offsetY = topLeft.y();

    for (int i = 0; i < m_lives; i++) {
        painter->drawPixmap(offsetX + 10 + i * 30, offsetY + 10, m_heartTexture);
    }

    for (int i = 0; i < m_keysCollected; i++) {
        painter->drawPixmap(offsetX + 10 + i * 30, offsetY + 50, m_keyTexture);
    }
}

/*void HUD::updateKeysText() {
    m_keysTextItem->setPlainText(QString(QString::number(m_keysCollected) + "/" + QString::number(m_totalKeys)));
}*/
