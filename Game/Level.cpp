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

    painter->setRenderHint(QPainter::SmoothPixmapTransform, false);

    for (int row = 0; row < tileData.size(); ++row) {
        for (int col = 0; col < tileData[row].size(); ++col) {
            int tileIndex = tileData[row][col];
            if (tileIndex >= 0 && tileIndex < textures.size()) {
                int rows = tileData.size();
                int cols = tileData[row].size();
                int cellWidth = std::round(Widget::sceneData.scene->width() / cols);
                int cellHeight = std::round(Widget::sceneData.scene->height() / rows);

                painter->drawPixmap(int(col * cellWidth), int(row * cellHeight), cellWidth, cellHeight, textures[tileIndex]);
            }
        }
    }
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
        QPixmap(":/textures/wall.png"),

        QPixmap(":/textures/maps/grass_1.png"),
        QPixmap(":/textures/maps/grass_top_1.png"),
        QPixmap(":/textures/maps/grass_right_1.png"),
        QPixmap(":/textures/maps/grass_bottom_1.png"),
        QPixmap(":/textures/maps/grass_right_bottom_1.png"),
        QPixmap(":/textures/maps/grass_right_top_1.png"),
        QPixmap(":/textures/maps/grass_left_top_1.png"),
        QPixmap(":/textures/maps/grass_left_bottom_1.png")
    };
}
