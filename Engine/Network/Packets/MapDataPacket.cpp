#include "MapDataPacket.h"

#include <QDataStream>
#include <QIODevice>

MapDataPacket::MapDataPacket(const QString& name, const QVector<QString>& playerNames, int rows, int cols, const QVector<QVector<int>>& tileData, const QVector<QVector<int>>& collisionData, const QPoint& playerStart)
    : name(name), playerNames(playerNames), rows(rows), cols(cols), tileData(tileData), collisionData(collisionData), playerStart(playerStart) {}

QByteArray MapDataPacket::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);

    stream << static_cast<quint8>(Packet::Type::MapData);
    stream << name;
    stream << playerNames.size();
    for (auto n : playerNames) {
        stream << n;
    }
    stream << rows;
    stream << cols;
    stream << playerStart.x();
    stream << playerStart.y();

    for (const auto& row : tileData) {
        for (int tile : row) {
            stream << tile;
        }
    }

    for (const auto& row : collisionData) {
        for (int tile : row) {
            stream << tile;
        }
    }

    return data;
}

void MapDataPacket::deserialize(const QByteArray &data) {
    QDataStream stream(data);
    quint8 type;
    int playerX, playerY;

    stream >> type;
    stream >> name;

    qsizetype count;
    stream >> count;

    playerNames.clear();
    for (qsizetype i = 0; i < count; ++i) {
        QString name;
        stream >> name;
        if (stream.status() != QDataStream::Ok) {
            return;
        }
        playerNames.append(name);
    }

    stream >> rows;
    stream >> cols;
    stream >> playerX;
    stream >> playerY;
    playerStart = QPoint(playerX, playerY);

    tileData = QVector<QVector<int>>(rows, QVector<int>(cols, 0));
    collisionData = QVector<QVector<int>>(rows, QVector<int>(cols, 0));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            stream >> tileData[i][j];
        }
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            stream >> collisionData[i][j];
        }
    }
}
