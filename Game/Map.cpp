#include "Map.h"

#include <QFile>
#include <QRandomGenerator>

#include "widget.h"

Map::Map(const MapInfo &infos, QGraphicsItem *parent) : QGraphicsItem(parent), m_mapInfos(infos), m_cellWidth(64), m_cellHeight(64) {

}

void Map::generateLevel(int roomCount, int roomMinSize, int roomMaxSize, int mapMinSize, int mapMaxSize) {
    int size = QRandomGenerator::global()->bounded(mapMinSize, mapMaxSize);
    int tempRows = size;
    int tempCols = size;

    m_tileData = QVector<QVector<int>>(tempRows, QVector<int>(tempCols, 9));
    m_collisionData = m_tileData;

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

    m_rows = m_tileData.size() - 1;
    m_cols = m_tileData[0].size() - 1;

    if (!rooms.isEmpty()) {
        QRect selectedRoom = rooms[QRandomGenerator::global()->bounded(rooms.size())];

        int startX = QRandomGenerator::global()->bounded(selectedRoom.left(), selectedRoom.right());
        int startY = QRandomGenerator::global()->bounded(selectedRoom.top(), selectedRoom.bottom());

        m_playerStartPosition = QPoint(startX, startY);
    }

    m_miniMap = new MiniMap(Widget::sceneData.width - 160, 10, m_tileData, m_cols, m_rows, this);
}

void Map::createRoom(int x, int y, int w, int h) {
    for (int i = y; i < y + h; ++i) {
        for (int j = x; j < x + w; ++j) {
            m_tileData[i][j] = 0;
            m_collisionData[i][j] = 0;
        }
    }
}

void Map::createCorridor(int x1, int y1, int x2, int y2) {
    while (x1 != x2) {
        m_tileData[y1][x1] = 0;
        m_collisionData[y1][x1] = 0;
        x1 += (x1 < x2) ? 1 : -1;
    }
    while (y1 != y2) {
        m_tileData[y1][x1] = 0;
        m_collisionData[y1][x1] = 0;
        y1 += (y1 < y2) ? 1 : -1;
    }
}

QRectF Map::boundingRect() const {
    return QRectF(0, 0, m_cols * m_cellWidth, m_rows * m_cellHeight);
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

    for (int row = 0; row < m_rows; ++row) {
        for (int col = 0; col < m_cols; ++col) {
            int x = col * m_cellWidth;
            int y = row * m_cellHeight;
            int tileIndex = m_tileData[row][col];
            if (tileIndex >= 0 && tileIndex < m_mapInfos.textures.size()) {
                painter->drawPixmap(x, y, m_cellWidth, m_cellHeight, m_mapInfos.textures[tileIndex]);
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
    if (m_miniMap) {
        m_miniMap->updateMiniMap(playerPosition, miniMapPosition);
    }
}

void Map::loadLevel(const QVector<QString>& names) {
    if (m_mapInfos.procedural) {
        generateLevel(3, 6, 8, 30, 40);
    } else {
        QFile file(m_mapInfos.filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "Impossible d'ouvrir le fichier:" << m_mapInfos.filePath;
            return;
        }

        QTextStream in(&file);
        m_tileData.clear();

        while (!in.atEnd()) {
            QString line = in.readLine();
            QVector<int> row;
            for (const QString &tile : line.split(',')) {
                row.append(tile.toInt());
            }
            m_tileData.append(row);
        }

        file.close();

        QFile collisionFile(m_mapInfos.collisionFilePath);
        if (!collisionFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "Impossible d'ouvrir le fichier de collisions:" << m_mapInfos.collisionFilePath;
            return;
        }

        QTextStream collisionIn(&collisionFile);
        m_collisionData.clear();

        while (!collisionIn.atEnd()) {
            QString line = collisionIn.readLine();
            QVector<int> row;
            for (const QString &cell : line.split(',')) {
                row.append(cell.toInt());
            }
            m_collisionData.append(row);
        }
        collisionFile.close();

        m_rows = m_tileData.size() - 1;
        m_cols = m_tileData[0].size() - 1;

        m_cellWidth = std::round(Widget::sceneData.width / m_cols);
        m_cellHeight = std::round(Widget::sceneData.height / m_rows);
    }

    for (const QString& p : names) {
        m_players[p] = new Player(getPlayerStartPosition().x(), getPlayerStartPosition().y(), m_cellWidth, m_cellHeight, this);
    }
}

void Map::loadLevel(const QVector<QVector<int>>& tileData, const QVector<QVector<int>>& collisionData, const QPoint& playerStart, const QVector<QString>& names) {
    m_tileData.clear();
    m_tileData = tileData;

    m_collisionData.clear();
    m_collisionData = collisionData;

    for (const QString& p : names) {
        m_players[p] = new Player(playerStart.x(), playerStart.y(), m_cellWidth, m_cellHeight, this);
    }
}

bool Map::canMoveTo(int x, int y) {
    int col = x / m_cellWidth;
    int row = y / m_cellHeight;

    if (row < 0 || row >= m_rows || col < 0 || col >= m_cols) {
        return false;
    }

    return m_collisionData[row][col] == 0;
}

Player* Map::getPlayer(const QString& name) {
    if (m_players.contains(name))
        return m_players[name];

    return nullptr;
}
