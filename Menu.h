#ifndef MENU_H
#define MENU_H

#include <QGraphicsItemGroup>
#include <QGraphicsScene>
#include "Button.h"

class MenuManager;

class Menu : public QGraphicsItemGroup {
public:
    explicit Menu(QGraphicsScene *scene, MenuManager *menuManager);
    virtual ~Menu();

    virtual void setup() = 0;
    void clear();

protected:
    QGraphicsScene *scene;
    MenuManager *menuManager;
};

#endif // MENU_H
