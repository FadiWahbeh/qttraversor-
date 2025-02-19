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

        /*

        QVector<QVector<int>> tileData = dungeonProceduralGenerator.getTileData();
        for (int col = 0; col < dungeonProceduralGenerator.getTileData().size(); col++) {
            for (int row = 0; row < dungeonProceduralGenerator.getTileData()[0].size(); row++) {
                m_tileData[col][row] = dungeonProceduralGenerator.getTileData()[col][row];
                m_collisionData[col][row] = 0;
            }
        }*/
        //m_tileData = std::move(tileData);

        /*for (auto col : dungeonProceduralGenerator.getTileData()) {
            for (auto row : col) {
                int newX = pos.x();
                int newY = pos.y();
                m_tileData[newY][newX] = 2;
                m_collisionData[newY][newX] = 0;
            }
        }*/

        //m_rows = m_tileData.size() - 1;
        //m_cols = m_tileData[0].size() - 1;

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
