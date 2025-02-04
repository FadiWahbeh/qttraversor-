#include "DropdownMenu.h"
#include <QGraphicsSceneMouseEvent>
#include <QPen>

DropdownMenu::DropdownMenu(qreal x, qreal y, qreal width, qreal height, const QStringList &options, QGraphicsItem *parent)
    : QGraphicsItem(parent), options(options), menuOpen(false), selectedOption(options.isEmpty() ? "" : options.first()) {

    buttonRect = QRectF(x, y, width, height);

    qreal optionHeight = height;
    for (int i = 0; i < options.size(); ++i) {
        optionRects.append(QRectF(x, y + (i + 1) * optionHeight, width, optionHeight));
    }
}

QRectF DropdownMenu::boundingRect() const {
    if (menuOpen) {
        return QRectF(buttonRect.x(), buttonRect.y(), buttonRect.width(), buttonRect.height() + optionRects.size() * buttonRect.height());
    }
    return buttonRect;
}

void DropdownMenu::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    painter->setBrush(Qt::white);
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(buttonRect);

    painter->setPen(Qt::black);
    painter->drawText(buttonRect, Qt::AlignCenter, selectedOption);

    if (menuOpen) {
        for (int i = 0; i < options.size(); ++i) {
            painter->setBrush(Qt::lightGray);
            painter->drawRect(optionRects[i]);
            painter->setPen(Qt::black);
            painter->drawText(optionRects[i], Qt::AlignCenter, options[i]);
        }
    }
}

void DropdownMenu::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (buttonRect.contains(event->pos())) {
        toggleMenu();
    } else if (menuOpen) {
        int index = getOptionIndexAt(event->pos());
        if (index != -1) {
            selectedOption = options[index];
            emit optionSelected(selectedOption);
            toggleMenu();
        } else {
            toggleMenu();
        }
    }
    update();
}

void DropdownMenu::toggleMenu() {
    menuOpen = !menuOpen;
    qDebug() << "Menu Open: " << menuOpen;
    update();
}

int DropdownMenu::getOptionIndexAt(const QPointF &pos) const {
    for (int i = 0; i < optionRects.size(); ++i) {
        if (optionRects[i].contains(pos)) {
            return i;
        }
    }
    return -1;
}
