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

    QString line = in.readLine();
    QStringList lineSplited = line.split(" ");
    qDebug() << lineSplited;
    QString id = lineSplited.at(0);
    qDebug() << id;
    int row = lineSplited.at(1).toInt();
    qDebug() << row;
    int col = lineSplited.at(2).toInt();
    qDebug() << col;
    if (id == "-tiles") {
        tileData.clear();

        for (int i = 0; i < col; i++) {
            QString tilesLine = in.readLine();
            QVector<int> row;
            for (const QString &tile : tilesLine.split(',')) {
                row.append(tile.toInt());
            }
            tileData.append(row);
        }
    }

    /*line = in.readLine();
    lineSplited = line.split(" ");
    id = lineSplited[0];
    rows = lineSplited[1].toInt();
    cols = lineSplited[2].toInt();
    if (id == "-collisions") {
        collisionData.clear();

        QString collisionsLine = in.readLine();
        QVector<int> row;
        for (const QString &cell : collisionsLine.split(',')) {
            row.append(cell.toInt());
        }
        collisionData.append(row);
    }

    line = in.readLine();
    lineSplited = line.split(" ");
    id = lineSplited[0];
    rows = lineSplited[1].toInt();
    cols = lineSplited[2].toInt();
    if (id == "-items") {
        itemData.clear();

        QString itemsLine = in.readLine();
        QVector<int> row;
        for (const QString &cell : itemsLine.split(',')) {
            row.append(cell.toInt());
        }
        itemData.append(row);
    }*/

    file.close();

    ////////////////////////////////

    /*QTextStream in(&file);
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

    QFile collisionFile(mapInfos.collisionFilePath);
    if (!collisionFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Impossible d'ouvrir le fichier de collisions:" << mapInfos.collisionFilePath;
        return;
    }

    QTextStream collisionIn(&collisionFile);
    collisionData.clear();

    while (!collisionIn.atEnd()) {
        QString line = collisionIn.readLine();
        QVector<int> row;
        for (const QString &cell : line.split(',')) {
            row.append(cell.toInt());
        }
        collisionData.append(row);
    }
    collisionFile.close();*/

    ///////////////////////////////

    rows = tileData.size() - 1;
    cols = tileData[0].size() - 1;

    cellWidth = std::round(Widget::sceneData.width / cols);
    cellHeight = std::round(Widget::sceneData.height / rows);

    for (QString p : names) {
        players[p] = new Player(3, 3, cellWidth, cellHeight, this);
    }
}

bool Map::canMoveTo(int x, int y) {
    int col = x / cellWidth;
    int row = y / cellHeight;

    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        return false;
    }

    return collisionData[row][col] == 0;
}

Player* Map::getPlayer(const QString& name) {
    if (players.contains(name))
        return players[name];

    return nullptr;
}
