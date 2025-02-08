#include "Menu.h"

#include "MenuManager.h"

#include "../../widget.h"

Menu::Menu()
{
    setHandlesChildEvents(false);
}

Menu::~Menu() {
    clear();
}

void Menu::clear() {
    for (QGraphicsItem *item : childItems()) {
        Widget::sceneData.scene->removeItem(item);
        delete item;
    }
}
