/*#ifndef DROPDOWNMENU_H
#define DROPDOWNMENU_H

#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QGraphicsSceneMouseEvent>
#include <QList>
#include <QObject>

class DropdownMenu : public QObject, public QGraphicsRectItem {
    Q_OBJECT

public:
    explicit DropdownMenu(QGraphicsItem *parent = nullptr);
    ~DropdownMenu();

    void addItem(const QString &text);  // Ajouter un élément au menu
    void toggleMenu();  // Ouvrir/fermer le menu
    bool isOpen() const { return open; }

    void updateMenuItems();

signals:
    void itemSelected(const QString &item);  // Signal émis lorsque l'utilisateur sélectionne un élément

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;  // Gérer les clics
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;  // Gérer les clics sur les options

private:
    QList<QGraphicsRectItem*> optionItems;  // Liste des rectangles des options
    QList<QGraphicsTextItem*> optionTextItems;  // Liste des textes des options
    QList<QString> items;  // Liste des textes des options
    bool open;  // État du menu (ouvert ou fermé)
};

#endif // DROPDOWNMENU_H*/
