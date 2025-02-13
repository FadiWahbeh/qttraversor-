#ifndef MENU_H
#define MENU_H

#include <QGraphicsItemGroup>
#include <QGraphicsScene>

class MenuManager;

class Menu : public QGraphicsItemGroup {
public:
    explicit Menu();
    virtual ~Menu();

    virtual void setup() = 0;
    virtual void resize() = 0;
    virtual void update();
    void clear();
};

#endif // MENU_H
