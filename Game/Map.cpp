#include "Map.h"

#include <QFile>
#include <QRandomGenerator>

#include "widget.h"

Map::Map(const MapInfo &infos, QGraphicsItem *parent) : QGraphicsItem(parent), mapInfos(infos) {

}

void Map::generateLevel(int roomCount, int roomMinSize, int roomMaxSize, int mapMinSize, int mapMaxSize) {
    int size = QRandomGenerator::global()->bounded(mapMinSize, mapMaxSize);
    int tempRows = size;
    int tempCols = size;

    tileData = QVector<QVector<int>>(tempRows, QVector<int>(tempCols, 9));
    collisionData = tileData;

    QVector<QRect> rooms;
    QVector<QPoint> roomCenters;

    for (int i = 0; i < roomCount; ++i) {
        int w = QRandomGenerator::global()->bounded(roomMinSize, roomMaxSize);
        int h = QRandomGenerator::global()->bounded(roomMinSize, roomMaxSize);
        int x = QRandomGenerator::global()->bounded(1, tempCols - w - 1);
        int y = QRandomGenerator::global()->bounded(1, tempRows - h - 1);

        createRoom(x, y, w, h);
        rooms.append(QRect(x, y, w, h));
        roomCenters.append(QPoint(x + w / 2, y + h / 2));
    }

    for (int i = 1; i < roomCenters.size(); ++i) {
        createCorridor(roomCenters[i - 1].x(), roomCenters[i - 1].y(), roomCenters[i].x(), roomCenters[i].y());
    }

    rows = tileData.size() - 1;
    cols = tileData[0].size() - 1;

    cellWidth = 64;
    cellHeight = 64;

    if (!rooms.isEmpty()) {
        QRect selectedRoom = rooms[QRandomGenerator::global()->bounded(rooms.size())];

        int startX = QRandomGenerator::global()->bounded(selectedRoom.left(), selectedRoom.right());
        int startY = QRandomGenerator::global()->bounded(selectedRoom.top(), selectedRoom.bottom());

        playerStartPosition = QPoint(startX, startY);
    }

    miniMap = new MiniMap(Widget::sceneData.width - 160, 10, tileData, cols, rows, this);
}

void Map::createRoom(int x, int y, int w, int h) {
    for (int i = y; i < y + h; ++i) {
        for (int j = x; j < x + w; ++j) {
            tileData[i][j] = 0;
            collisionData[i][j] = 0;
        }
    }
}

void Map::createCorridor(int x1, int y1, int x2, int y2) {
    while (x1 != x2) {
        tileData[y1][x1] = 0;
        collisionData[y1][x1] = 0;
        x1 += (x1 < x2) ? 1 : -1;
    }
    while (y1 != y2) {
        tileData[y1][x1] = 0;
        collisionData[y1][x1] = 0;
        y1 += (y1 < y2) ? 1 : -1;
    }
}

QRectF Map::boundingRect() const {
    return QRectF(0, 0, cols * cellWidth, rows * cellHeight);
}

void Map::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::SmoothPixmapTransform, false);

    //cellWidth = std::round(Widget::sceneData.width / cols);
    //cellHeight = std::round(Widget::sceneData.height / rows);

    /*for (int row = 0; row < tileData.size(); ++row) {
        for (int col = 0; col < tileData[row].size(); ++col) {
            int tileIndex = tileData[row][col];
            if (tileIndex >= 0 && tileIndex < mapInfos.textures.size()) {
                painter->drawPixmap(int(col * cellWidth), int(row * cellHeight), cellWidth, cellHeight, mapInfos.textures[tileIndex]);
            }
        }
    }*/

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            int x = col * cellWidth;
            int y = row * cellHeight;
            int tileIndex = tileData[row][col];
            if (tileIndex >= 0 && tileIndex < mapInfos.textures.size()) {
                painter->drawPixmap(x, y, cellWidth, cellHeight, mapInfos.textures[tileIndex]);
            }
        }
    }

    /*for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            int x = col * cellWidth;
            int y = row * cellHeight;

            if (tileData[row][col] == 1) {
                painter->setBrush(Qt::black);
            } else {
                painter->setBrush(Qt::gray);
            }
            painter->drawRect(x, y, cellWidth, cellHeight);
        }
    }*/
}

void Map::updateMiniMap(QPoint playerPosition, QPoint miniMapPosition) {
    if (miniMap) {
        miniMap->updateMiniMap(playerPosition, miniMapPosition);
    }
}

void Map::loadLevel(const QVector<QString>& names) {
    /*QFile file(mapInfos.filePath);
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
    collisionFile.close();

    rows = tileData.size() - 1;
    cols = tileData[0].size() - 1;

    cellWidth = std::round(Widget::sceneData.width / cols);
    cellHeight = std::round(Widget::sceneData.height / rows);*/

    generateLevel(3, 6, 8, 30, 40);

    for (QString p : names) {
        players[p] = new Player(getPlayerStartPosition().x(), getPlayerStartPosition().y(), cellWidth, cellHeight, this);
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
