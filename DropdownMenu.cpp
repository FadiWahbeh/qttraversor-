/*#include "DropdownMenu.h"
#include <QGraphicsSceneMouseEvent>
#include <QDebug>
#include <QGraphicsScene>
#include <QBrush>

DropdownMenu::DropdownMenu(QGraphicsItem *parent) :
    QGraphicsRectItem(parent), open(false) {
    setRect(0, 0, 200, 40);  // Taille du menu (vous pouvez ajuster cette valeur)
    setBrush(QBrush(Qt::lightGray));  // Couleur de fond du menu
    setPen(Qt::NoPen);  // Pas de bordure pour le menu

    // Créer un rectangle pour le bouton du menu
    QGraphicsRectItem *button = new QGraphicsRectItem(0, 0, rect().width(), 40, this);
    button->setBrush(Qt::darkGray);  // Couleur du bouton
    button->setPen(Qt::NoPen);  // Pas de bordure
}

DropdownMenu::~DropdownMenu() {
    // Nettoyer les options
    for (auto option : optionItems) {
        delete option;
    }
    for (auto optionText : optionTextItems) {
        delete optionText;
    }
}

void DropdownMenu::addItem(const QString &text) {
    items.append(text);
    updateMenuItems();
}

void DropdownMenu::toggleMenu() {
    open = !open;
    updateMenuItems();
}

void DropdownMenu::updateMenuItems() {
    // Nettoyer les anciens éléments
    for (auto option : optionItems) {
        scene()->removeItem(option);
        delete option;
    }
    for (auto optionText : optionTextItems) {
        scene()->removeItem(optionText);
        delete optionText;
    }
    optionItems.clear();
    optionTextItems.clear();

    if (open) {
        float yOffset = 40;  // Position sous le bouton du menu
        for (const QString &itemText : items) {
            // Créer le rectangle de l'option
            QGraphicsRectItem *optionRect = new QGraphicsRectItem(0, yOffset, rect().width(), 40, this);
            optionRect->setBrush(Qt::lightGray);  // Fond de l'option
            optionRect->setPen(Qt::NoPen);  // Pas de bordure
            optionItems.append(optionRect);

            // Créer le texte de l'option
            QGraphicsTextItem *textItem = new QGraphicsTextItem(itemText, this);
            textItem->setPos(10, yOffset + 10);  // Positionner le texte dans le rectangle
            optionTextItems.append(textItem);

            yOffset += 40;  // Décaler pour la prochaine option
        }
    }
}

void DropdownMenu::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    // Vérifier si le clic est sur le menu
    if (!open) {
        toggleMenu();
        return;
    }

    // Vérifier si le clic est sur une option
    for (int i = 0; i < optionItems.size(); ++i) {
        if (optionItems[i]->contains(event->pos())) {
            emit itemSelected(items[i]);  // Émettre le signal de sélection de l'option
            toggleMenu();  // Fermer le menu après la sélection
            return;
        }
    }

    // Fermer le menu si on clique à l'extérieur
    toggleMenu();
}

void DropdownMenu::mouseReleaseEvent(QGraphicsSceneMouseEvent *event) {
    // Aucun traitement particulier ici, mais peut-être utile pour d'autres interactions
}*/
