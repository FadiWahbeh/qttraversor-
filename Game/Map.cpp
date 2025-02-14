#include "Map.h"

#include <QFile>

#include "widget.h"

Map::Map(const MapInfo &infos, QGraphicsItem *parent) : QGraphicsItem(parent), mapInfos(infos) {

}

QRectF Map::boundingRect() const {
    return QRectF(0, 0, Widget::sceneData.width, Widget::sceneData.height);
}

void Map::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::SmoothPixmapTransform, false);

    cellWidth = std::round(Widget::sceneData.width / cols);
    cellHeight = std::round(Widget::sceneData.height / rows);

    for (int row = 0; row < tileData.size(); ++row) {
        for (int col = 0; col < tileData[row].size(); ++col) {
            int tileIndex = tileData[row][col];
            if (tileIndex >= 0 && tileIndex < mapInfos.textures.size()) {
                painter->drawPixmap(int(col * cellWidth), int(row * cellHeight), cellWidth, cellHeight, mapInfos.textures[tileIndex]);
            }
        }
    }
}

void Map::loadLevel(const QVector<QString>& names) {
    QFile file(mapInfos.filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Impossible d'ouvrir le fichier:" << mapInfos.filePath;
        return;
    }

    QTextStream in(&file);
    tileData.clear();

    while (!in.atEnd()) {
        QString line = in.readLine();
        QVector<int> row;
        for (const QString &tile : line.split(',')) {
            row.append(tile.toInt());
        }
        tileData.append(row);
    }

    file.close();

    rows = tileData.size();
    cols = tileData[0].size();

    cellWidth = std::round(Widget::sceneData.width / cols);
    cellHeight = std::round(Widget::sceneData.height / rows);

    for (QString p : names) {
        players[p] = new Player(0, 0, cellWidth, cellHeight, this);
    }
}

Player* Map::getPlayer(const QString& name) {
    if (players.contains(name))
        return players[name];

    return nullptr;
}
