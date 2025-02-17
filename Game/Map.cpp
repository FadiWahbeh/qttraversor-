#include "Map.h"

#include <QFile>
#include <QRandomGenerator>

#include "widget.h"

Map::Map(const MapInfo &infos, QGraphicsItem *parent) :
    QGraphicsItem(parent),
    m_tileData({{}}),
    m_collisionData({{}}),
    m_itemData({{}}),
    connectedRooms({}),
    m_mapInfos(infos),
    m_playerStartPosition(QPoint(0, 0)),
    m_rows(0),
    m_cols(0),
    m_cellWidth(64),
    m_cellHeight(64),
    m_bossPosition(QPoint(0, 0)),
    m_shopPosition(QPoint(0, 0)),
    m_treasurePosition(QPoint(0, 0)) {

}

void Map::generateLevel(int roomMinSize, int roomMaxSize, int mapMinSize, int mapMaxSize) {
    int size = (mapMaxSize > mapMinSize) ? QRandomGenerator::global()->bounded(mapMinSize, mapMaxSize) : mapMinSize;
    m_tileData = QVector<QVector<int>>(size, QVector<int>(size, 1));
    m_collisionData = QVector<QVector<int>>(size, QVector<int>(size, 1));

    BSPNode* root = new BSPNode{ QRect(1, 1, size - 2, size - 2) };
    QVector<BSPNode*> leaves;
    splitBSP(root, roomMinSize + 2, leaves);

    QVector<QRect> rooms;
    QVector<QPoint> roomCenters;

    for (BSPNode* leaf : leaves) {
        int w = QRandomGenerator::global()->bounded(roomMinSize, qMin(leaf->room.width(), roomMaxSize));
        int h = QRandomGenerator::global()->bounded(roomMinSize, qMin(leaf->room.height(), roomMaxSize));
        int x = QRandomGenerator::global()->bounded(leaf->room.x(), leaf->room.x() + leaf->room.width() - w);
        int y = QRandomGenerator::global()->bounded(leaf->room.y(), leaf->room.y() + leaf->room.height() - h);

        //createRoom(x, y, w, h);
        QRect room(x, y, w, h);
        rooms.append(room);
        roomCenters.append(room.center());
        leaf->room = room;
    }

    for (int i = 1; i < roomCenters.size(); ++i) {
        QPoint room1 = roomCenters[i - 1];
        QPoint room2 = roomCenters[i];

        QRect room1rect = rooms[i - 1];
        QRect room2rect = rooms[i];

        if (!connectedRooms.contains(QPair<QPoint, QPoint>(room1, room2)) &&
            !connectedRooms.contains(QPair<QPoint, QPoint>(room2, room1))) {
            createCorridor(room1.x(), room1.y(), room2.x(), room2.y());
            adjustCorridor(room1.x(), room1.y(), room2.x(), room2.y(), room1rect.width(), room1rect.height(), room2rect.width(), room2rect.height());
            connectedRooms.insert(QPair<QPoint, QPoint>(room1, room2));
        }
    }

    if (!rooms.isEmpty()) {
        m_playerStartPosition = rooms.first().center();
        m_bossPosition = rooms.last().center();
        m_shopPosition = rooms[QRandomGenerator::global()->bounded(1, rooms.size() - 2)].center();
        m_treasurePosition = rooms[QRandomGenerator::global()->bounded(1, rooms.size() - 2)].center();
    }

    delete root;
    m_rows = m_tileData.size() - 1;
    m_cols = m_tileData[0].size() - 1;
}

void Map::splitBSP(BSPNode* node, int minSize, QVector<BSPNode*>& leaves) {
    if (node->room.width() > minSize * 2 || node->room.height() > minSize * 2) {
        bool splitH = node->room.width() < node->room.height();
        if (node->room.width() > node->room.height() && QRandomGenerator::global()->bounded(2)) {
            splitH = false;
        }

        int splitPos = QRandomGenerator::global()->bounded(minSize, (splitH ? node->room.height() : node->room.width()) - minSize);
        if (splitH) {
            node->left = new BSPNode{ QRect(node->room.x(), node->room.y(), node->room.width(), splitPos) };
            node->right = new BSPNode{ QRect(node->room.x(), node->room.y() + splitPos, node->room.width(), node->room.height() - splitPos) };
        } else {
            node->left = new BSPNode{ QRect(node->room.x(), node->room.y(), splitPos, node->room.height()) };
            node->right = new BSPNode{ QRect(node->room.x() + splitPos, node->room.y(), node->room.width() - splitPos, node->room.height()) };
        }

        splitBSP(node->left, minSize, leaves);
        splitBSP(node->right, minSize, leaves);
    } else {
        leaves.append(node);
    }
}

void Map::createRoom(int x, int y, int w, int h) {
    for (int i = y; i < y + h; ++i) {
        for (int j = x; j < x + w; ++j) {
            if (i == y && j == x) m_tileData[i][j] = 9;                         // Coin haut-gauche
            else if (i == y && j == x + w - 1) m_tileData[i][j] = 10;           // Coin haut-droit
            else if (i == y + h - 1 && j == x) m_tileData[i][j] = 7;            // Coin bas-gauche
            else if (i == y + h - 1 && j == x + w - 1) m_tileData[i][j] = 8;    // Coin bas-droit
            else if (i == y) m_tileData[i][j] = 3;                              // Mur haut
            else if (i == y + h - 1) m_tileData[i][j] = 4;                      // Mur bas
            else if (j == x) m_tileData[i][j] = 5;                              // Mur gauche
            else if (j == x + w - 1) m_tileData[i][j] = 6;                      // Mur droit
            else m_tileData[i][j] = 2;                                          // Sol

            m_collisionData[i][j] = (m_tileData[i][j] == 2) ? 0 : 1;
        }
    }
}

void Map::createCorridor(int x1, int y1, int x2, int y2) {
    while (x1 != x2) {
        m_tileData[y1][x1] = 2;
        m_collisionData[y1][x1] = 0;

        if (x1 > 0 && x1 < m_tileData[0].size() - 1 && y1 > 0 && y1 < m_tileData.size() - 1) {
            // Mur du haut du couloir
            if (y1 > 0 && m_tileData[y1 - 1][x1] != 2) {
                m_tileData[y1 - 1][x1] = 3;
            }
            // Mur du bas du couloir
            if (y1 < m_tileData.size() - 1 && m_tileData[y1 + 1][x1] != 2) {
                m_tileData[y1 + 1][x1] = 4;
            }
            // Mur de gauche du couloir
            if (x1 > 0 && m_tileData[y1][x1 - 1] != 2) {
                m_tileData[y1][x1 - 1] = 5;
            }
            // Mur de droite du couloir
            if (x1 < m_tileData[0].size() - 1 && m_tileData[y1][x1 + 1] != 2) {
                m_tileData[y1][x1 + 1] = 6;
            }
        }

        x1 += (x1 < x2) ? 1 : -1;
    }

    while (y1 != y2) {
        m_tileData[y1][x1] = 2;
        m_collisionData[y1][x1] = 0;

        if (x1 > 0 && x1 < m_tileData[0].size() - 1 && y1 > 0 && y1 < m_tileData.size() - 1) {
            // Mur du haut du couloir
            if (y1 > 0 && m_tileData[y1 - 1][x1] != 2) {
                m_tileData[y1 - 1][x1] = 3;
            }
            // Mur du bas du couloir
            if (y1 < m_tileData.size() - 1 && m_tileData[y1 + 1][x1] != 2) {
                m_tileData[y1 + 1][x1] = 4;
            }
            // Mur de gauche du couloir
            if (x1 > 0 && m_tileData[y1][x1 - 1] != 2) {
                m_tileData[y1][x1 - 1] = 5;
            }
            // Mur de droite du couloir
            if (x1 < m_tileData[0].size() - 1 && m_tileData[y1][x1 + 1] != 2) {
                m_tileData[y1][x1 + 1] = 6;
            }
        }

        y1 += (y1 < y2) ? 1 : -1;
    }

}

void Map::adjustCorridor(int x1, int y1, int x2, int y2, int r1w, int r1h, int r2w, int r2h) {
    /*while (x1 != x2) {
        if (x1 < x2) {
            m_tileData[y1][x1] = 8;
            m_tileData[y1][x1] = 8;
        } else {
            m_tileData[y1][x1] = 8;
            m_tileData[y1][x1] = 8;
        }

        x1 += (x1 < x2) ? 1 : -1;
    }*/
    /*if (x1 > 0 && x1 < m_tileData[0].size() - 1 && y1 > 0 && y1 < m_tileData.size() - 1) {
        if (x1 != x2) {
            if (x1 < x2) {
                m_tileData[y2 + 1][x2 - r2w / 2] = 8;
                m_tileData[y2 - 1][x2 - r2w / 2] = 10;
            } else {
                m_tileData[y1 + 1][x1 + r1w / 2] = 9;
                m_tileData[y1 - 1][x1 + r1w / 2] = 7;
            }
        }

        if (y1 != y2) {
            if (y1 < y2) {
                m_tileData[y2 + r2h / 2][x2 + 1] = 6;
                m_tileData[y2 - r2h / 2][x2 + 1] = 4;
            } else {
                m_tileData[y1 + r1h / 2][x1 + 1] = 5;
                m_tileData[y1 - r1h / 2][x1 + 1] = 3;
            }
        }
    }*/
}

QRectF Map::boundingRect() const {
    if (m_mapInfos.procedural) {
        return QRectF(0, 0, m_cols * m_cellWidth, m_rows * m_cellHeight);
    } else {
        return QRectF(0, 0, Widget::sceneData.width, Widget::sceneData.height);
    }
}

void Map::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::SmoothPixmapTransform, false);

    if (!m_mapInfos.procedural) {
        m_cellWidth = std::round(static_cast<float>(Widget::sceneData.width) / static_cast<float>(m_cols));
        m_cellHeight = std::round(static_cast<float>(Widget::sceneData.height) / static_cast<float>(m_rows));
    }

    for (int row = 0; row < m_rows; ++row) {
        for (int col = 0; col < m_cols; ++col) {
            int tileIndex = m_tileData[row][col];
            if (tileIndex >= 0 && tileIndex < m_mapInfos.textures.size()) {
                painter->drawPixmap(int(col * m_cellWidth), int(row * m_cellHeight), m_cellWidth, m_cellHeight, m_mapInfos.textures[tileIndex]);
            }
        }
    }
}

void Map::loadLevel() {
    if (m_mapInfos.procedural) {
        generateLevel(10, 18, 60, 60);
    } else {
        QFile file(m_mapInfos.filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "Impossible d'ouvrir le fichier:" << m_mapInfos.filePath;
            return;
        }

        QTextStream in(&file);

        QString line;
        QStringList lineSplited;
        QString id;
        int col_count;

        while (!in.atEnd()) {
            line = in.readLine().trimmed();

            if (line.isEmpty()) {
                continue;
            }

            lineSplited = line.split(" ");

            id = lineSplited.at(0);
            col_count = lineSplited.at(1).toInt();

            if (id == "-tiles") {
                m_tileData.clear();
                for (int i = 0; i < col_count; i++) {
                    QString tilesLine = in.readLine().trimmed();
                    QVector<int> row;
                    for (const QString &tile : tilesLine.split(',')) {
                        row.append(tile.trimmed().toInt());
                    }
                    m_tileData.append(row);
                }
            } else if (id == "-collision") {
                m_collisionData.clear();
                for (int i = 0; i < col_count; i++) {
                    QString collisionsLine = in.readLine().trimmed();
                    QVector<int> row;
                    for (const QString &cell : collisionsLine.split(',')) {
                        row.append(cell.trimmed().toInt());
                    }
                    m_collisionData.append(row);
                }
            } else if (id == "-items") {
                m_itemData.clear();
                for (int i = 0; i < col_count; i++) {
                    QString itemsLine = in.readLine().trimmed();
                    QVector<int> row;
                    for (const QString &cell : itemsLine.split(',')) {
                        row.append(cell.trimmed().toInt());
                    }
                    m_itemData.append(row);
                }
            }
        }

        file.close();

        m_rows = m_tileData.size();
        m_cols = m_tileData[0].size();

        m_cellWidth = std::round(static_cast<float>(Widget::sceneData.width) / static_cast<float>(m_cols));
        m_cellHeight = std::round(static_cast<float>(Widget::sceneData.height) / static_cast<float>(m_rows));
    }
}

void Map::loadLevel(const QVector<QVector<int>>& tileData, const QVector<QVector<int>>& collisionData, const QPoint& playerStart) {
    m_tileData.clear();
    m_tileData = tileData;

    m_collisionData.clear();
    m_collisionData = collisionData;

    m_rows = m_tileData.size();
    m_cols = m_tileData[0].size();

    m_playerStartPosition = playerStart;
}

bool Map::canMoveTo(int x, int y) {
    if (y < 0 || y >= m_rows || x < 0 || x >= m_cols) {
        return false;
    }

    return m_collisionData[y][x] == 0;
}
