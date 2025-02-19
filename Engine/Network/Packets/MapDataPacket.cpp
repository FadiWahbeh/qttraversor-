#include "MapDataPacket.h"

#include <QDataStream>
#include <QIODevice>

MapDataPacket::MapDataPacket(const QString& name, const QVector<QString>& playerNames, int rows, int cols, const QVector<QVector<int>>& tileData, const QVector<QVector<int>>& collisionData, const QPoint& playerStart)
    : rows(rows), cols(cols), tileData(tileData), collisionData(collisionData), playerStart(playerStart), name(name), playerNames(playerNames) {}

QByteArray MapDataPacket::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);

    stream << static_cast<quint8>(getType())
           << name
           << playerNames.size();

    for (const auto& playerName : playerNames) {
        stream << playerName;
    }

    stream << cols << rows << playerStart.x() << playerStart.y();

    auto serializeMatrix = [&](const QVector<QVector<int>>& matrix) {
        for (const auto& row : matrix) {
            for (int value : row) {
                stream << value;
            }
        }
    };

    serializeMatrix(tileData);
    serializeMatrix(collisionData);

    return data;
}


bool MapDataPacket::deserialize(const QByteArray &data) {
    QDataStream stream(data);
    quint8 type;
    int playerX, playerY;

    stream >> type;
    //if (type != getType() || stream.status() != QDataStream::Ok)
        //return false;

    stream >> name;
    //if (stream.status() != QDataStream::Ok)
        //return false;

    qsizetype count;
    stream >> count;
    //if (stream.status() != QDataStream::Ok || count < 0)
        //return false;

    playerNames.clear();
    for (qsizetype i = 0; i < count; ++i) {
        QString playerName;
        stream >> playerName;
        if (stream.status() != QDataStream::Ok)
            return false;
        playerNames.append(playerName);
    }

    stream >> cols >> rows >> playerX >> playerY;
    //if (stream.status() != QDataStream::Ok || rows <= 0 || cols <= 0)
        //return false;

    playerStart = QPoint(playerX, playerY);

    tileData = QVector<QVector<int>>(cols, QVector<int>(rows, 1));
    collisionData = QVector<QVector<int>>(cols, QVector<int>(rows, 1));

    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < cols; ++i) {
            stream >> tileData[j][i];
            //if (stream.status() != QDataStream::Ok)
                //return false;
        }
    }

    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < cols; ++i) {
            stream >> collisionData[j][i];
            //if (stream.status() != QDataStream::Ok)
                //return false;
        }
    }

    return true;
}

