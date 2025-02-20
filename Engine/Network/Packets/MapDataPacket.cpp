#include "MapDataPacket.h"

#include <QDataStream>
#include <QIODevice>
#include <QDebug>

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

    if (type != static_cast<quint8>(getType())) {
        qWarning() << "Erreur : mauvais type de paquet reçu pour MapDataPacket. Attendu:"
                   << static_cast<quint8>(getType()) << ", Reçu:" << type;
        return false;
    }

    stream >> name;

    qsizetype count;
    stream >> count;

    playerNames.clear();
    for (qsizetype i = 0; i < count; ++i) {
        QString playerName;
        stream >> playerName;
        playerNames.append(playerName);
    }

    stream >> cols >> rows >> playerX >> playerY;

    playerStart = QPoint(playerX, playerY);

    tileData.resize(rows, QVector<int>(cols, 0));
    collisionData.resize(rows, QVector<int>(cols, 0));

    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < cols; ++i) {
            stream >> tileData[j][i];
        }
    }

    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < cols; ++i) {
            stream >> collisionData[j][i];
        }
    }

    return true;
}

