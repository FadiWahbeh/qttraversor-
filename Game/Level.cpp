#include "Level.h"

#include <QPainter>
#include <QFile>
#include <QTextStream>
#include <QDebug>

#include "widget.h"

Level::Level(const QString &filePath, QGraphicsItem *parent)
    : QGraphicsItem(parent), cellWidth(0), cellHeight(0) {
    loadLevel(filePath);

    rows = tileData.size();
    cols = tileData[0].size();

    cellWidth = std::round(Widget::sceneData.width / cols);
    cellHeight = std::round(Widget::sceneData.height / rows);
}

QRectF Level::boundingRect() const {
    if (tileData.isEmpty()) return QRectF();
    return QRectF(0, 0, Widget::sceneData.width, Widget::sceneData.height);
}

void Level::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::SmoothPixmapTransform, false);

    cellWidth = std::round(Widget::sceneData.width / cols);
    cellHeight = std::round(Widget::sceneData.height / rows);

    for (int row = 0; row < tileData.size(); ++row) {
        for (int col = 0; col < tileData[row].size(); ++col) {
            int tileIndex = tileData[row][col];
            if (tileIndex >= 0 && tileIndex < textures.size()) {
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
        QPixmap(":/textures/maps/grass_1.png"), //0

        QPixmap(":/textures/maps/grass_top_1.png"), //1
        QPixmap(":/textures/maps/grass_right_1.png"), //2
        QPixmap(":/textures/maps/grass_bottom_1.png"), //3
        QPixmap(":/textures/maps/grass_right_bottom_1.png"), //4
        QPixmap(":/textures/maps/grass_right_top_1.png"), //5
        QPixmap(":/textures/maps/grass_left_top_1.png"), //6
        QPixmap(":/textures/maps/grass_left_bottom_1.png"), //7
        QPixmap(":/textures/maps/grass_left.png"), //8

        QPixmap(":/textures/maps/dirt.png"), //9

        QPixmap(":/textures/maps/grass_left_bottom_corner.png"), //10
        QPixmap(":/textures/maps/grass_right_bottom_corner.png"), //11
        QPixmap(":/textures/maps/grass_right_top_corner.png"), //12
        QPixmap(":/textures/maps/grass_left_top_corner.png"), //13

        QPixmap(":/textures/maps/water_top.png"), //14
        QPixmap(":/textures/maps/water_right.png"), //15
        QPixmap(":/textures/maps/water_bottom.png"), //16
        QPixmap(":/textures/maps/water_right_bottom.png"), //17
        QPixmap(":/textures/maps/water_right_top.png"), //18
        QPixmap(":/textures/maps/water_left_top.png"), //19
        QPixmap(":/textures/maps/water_left_bottom.png"), //20
        QPixmap(":/textures/maps/water_left.png"), //21

        QPixmap(":/textures/maps/water.png") //22
    };
}
