#include "Menu.h"

#include "../../widget.h"

Menu::Menu()
{
    setHandlesChildEvents(false);
}

Menu::~Menu() {
    clear();

    qDebug() << "Destroy";
}

void Menu::clear() {
    for (QGraphicsItem *item : childItems()) {
        Widget::sceneData.scene->removeItem(item);
        delete item;
    }
}

void Menu::update() {

}
