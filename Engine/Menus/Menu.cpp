#include "Menu.h"

#include "../../widget.h"

Menu::Menu(int spacing) : spacing(spacing)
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

void Menu::applyLayout(int totalWidth, int totalHeight) {
    if (items.isEmpty()) return;

    int numRows = items.size();
    int buttonWidth = totalWidth / 4;
    int buttonHeight = buttonWidth * 0.4;

    int viewX = -Widget::sceneData.view->viewportTransform().dx();
    int viewY = -Widget::sceneData.view->viewportTransform().dy();

    int totalButtonsHeight = (buttonHeight * numRows) + (spacing * (numRows - 1));

    int yOffset = (totalHeight - totalButtonsHeight) / 2;

    int middleX = viewX + (totalWidth / 2 - buttonWidth / 2);

    for (const auto& layoutItem : items) {
        int x = middleX;
        int y = viewY + yOffset + layoutItem.row * (buttonHeight + spacing);

        layoutItem.item->setItemPosition(x, y);
        layoutItem.item->setItemSize(buttonWidth, buttonHeight);
    }
}
