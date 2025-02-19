#include "Map.h"

#include <QFile>
#include <QRandomGenerator>
#include <QtMath>
#include <QString>

#include "widget.h"

#include "MapGenerator/DungeonProceduralGenerator.h"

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
        DungeonProceduralGenerator dungeonProceduralGenerator;
        dungeonProceduralGenerator.generateDungeon();

        m_tileData = dungeonProceduralGenerator.getTileData();
        m_collisionData = dungeonProceduralGenerator.getCollisionData();

        m_playerStartPosition = dungeonProceduralGenerator.getStartPosition();
        m_bossPosition = dungeonProceduralGenerator.getBossPosition();
        m_shopPosition = dungeonProceduralGenerator.getShopPosition();
        m_treasurePosition = dungeonProceduralGenerator.getTreasurePosition();

        if (!m_tileData.isEmpty() && !m_tileData[0].isEmpty()) {
            m_rows = m_tileData.size() - 1;
            m_cols = m_tileData[0].size() - 1;
        } else {
            qWarning() << "Tile data is empty, unable to set rows and cols";
        }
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
    qDebug() << "Loading level with tileData size:" << tileData.size()
    << "x" << (tileData.isEmpty() ? 0 : tileData[0].size())
    << " and collisionData size:" << collisionData.size()
    << "x" << (collisionData.isEmpty() ? 0 : collisionData[0].size())
    << " Player start position:" << playerStart;

    if (tileData.isEmpty() || tileData[0].isEmpty()) {
        qWarning() << "Error: tileData is empty!";
        return;
    }

    if (collisionData.isEmpty() || collisionData[0].isEmpty()) {
        qWarning() << "Error: collisionData is empty!";
        return;
    }

    if (tileData.size() != collisionData.size() || tileData[0].size() != collisionData[0].size()) {
        qWarning() << "Error: tileData and collisionData have different sizes!";
        return;
    }

    if (playerStart.x() < 0 || playerStart.y() < 0 ||
        playerStart.x() >= tileData[0].size() || playerStart.y() >= tileData.size()) {
        qWarning() << "Error: Player start position is out of bounds!";
        return;
    }

    m_tileData.clear();
    m_tileData = tileData;

    m_collisionData.clear();
    m_collisionData = collisionData;

    m_rows = m_tileData.size();
    m_cols = m_tileData[0].size();

    m_playerStartPosition = playerStart;

    qDebug() << "Level loaded successfully. Rows:" << m_rows << "Cols:" << m_cols;
}


bool Map::canMoveTo(int x, int y) {
    if (y < 0 || y >= m_rows || x < 0 || x >= m_cols) {
        return false;
    }

    return m_collisionData[y][x] == 0;
}
