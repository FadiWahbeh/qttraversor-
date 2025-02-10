#include "Level.h"

#include <QPainter>
#include <QFile>
#include <QTextStream>
#include <QDebug>

#include "widget.h"

Level::Level(const QString &filePath, QGraphicsItem *parent)
    : QGraphicsItem(parent), tileSize(32) {
    loadLevel(filePath);
}

QRectF Level::boundingRect() const {
    if (tileData.isEmpty()) return QRectF();
    return QRectF(0, 0, tileData[0].size() * tileSize, tileData.size() * tileSize);
}

void Level::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    for (int row = 0; row < tileData.size(); ++row) {
        for (int col = 0; col < tileData[row].size(); ++col) {
            int tileIndex = tileData[row][col];
            if (tileIndex >= 0 && tileIndex < textures.size()) {
                //painter->drawPixmap(col * tileSize, row * tileSize, tileSize, tileSize, textures[tileIndex]);

                int rows = tileData.size();
                int cols = tileData[row].size();
                qreal cellWidth = Widget::sceneData.scene->width() / cols;
                qreal cellHeight = Widget::sceneData.scene->height() / rows;

                painter->drawPixmap(col * cellWidth, row * cellHeight, cellWidth, cellHeight, textures[tileIndex]);
            }
        }
    }
    /*
    int rows = grid.size();
    int cols = grid[0].size();
    qreal cellWidth = sceneData.scene->width() / cols;
    qreal cellHeight = sceneData.scene->height() / rows;

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            CellType cellType = grid[row][col];

            QGraphicsRectItem *cell = new QGraphicsRectItem(col * cellWidth, row * cellHeight, cellWidth, cellHeight);

            QPixmap texture = textures[cellType];
            QBrush brush(texture);
            brush.setTransform(QTransform().scale(cellWidth / texture.width(), cellHeight / texture.height()));
            cell->setBrush(brush);
            cell->setPen(Qt::NoPen);

            gridGroup->addToGroup(cell);
        }
    }
*/
}

void Level::loadLevel(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Impossible d'ouvrir le fichier:" << filePath;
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

    textures = {
        QPixmap(":/textures/nuage.png"),
        QPixmap(":/textures/water.png"),
        QPixmap(":/textures/oui.png"),
        QPixmap(":/textures/wall.png")
    };
}
