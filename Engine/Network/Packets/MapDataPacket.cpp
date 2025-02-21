#include "MapDataPacket.h"

#include <QDataStream>
#include <QIODevice>
#include <QDebug>

MapDataPacket::MapDataPacket(
    const QString& name,
    const QVector<QString>& playerNames,
    const QVector<QVector<int>>& tileData,
    const QVector<QVector<int>>& collisionData,
    const QVector<TrapInfo>& trapData,
    const QVector<DecorInfo>& decorData,
    const QVector<QPoint>& treasureData,
    const QPoint& bossPosition,
    const QPoint& playerStart) :

    name(name),
    playerNames(playerNames),
    tileData(tileData),
    collisionData(collisionData),
    trapData(trapData),
    decorData(decorData),
    treasureData(treasureData),
    bossPosition(bossPosition),
    playerStart(playerStart),
    cols(tileData.size()),
    rows(tileData[0].size())
{}

QByteArray MapDataPacket::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);

    stream << static_cast<quint8>(getType())
           << name
           << playerNames.size();

    for (const auto& playerName : playerNames) {
        stream << playerName;
    }

    stream << cols << rows;

    auto serializeMatrix = [&](const QVector<QVector<int>>& matrix) {
        for (const auto& row : matrix) {
            for (int value : row) {
                stream << value;
            }
        }
    };

    serializeMatrix(tileData);
    serializeMatrix(collisionData);

    stream << trapData.size();

    for (TrapInfo trap : trapData) {
        stream << trap.x;
        stream << trap.y;
        stream << trap.type;
    }

    stream << decorData.size();

    for (DecorInfo decor : decorData) {
        stream << decor.x;
        stream << decor.y;
        stream << decor.type;
    }

    stream << treasureData.size();

    for (QPoint position : treasureData) {
        stream << position.x();
        stream << position.y();
    }

    stream << bossPosition.x() << bossPosition.y();

    stream << playerStart.x() << playerStart.y();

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

    stream >> cols >> rows;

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

    qsizetype trapCount = 0;
    stream >> trapCount;

    for (int i = 0; i < trapCount; i++) {
        int x, y;
        TrapType type;
        stream >> x;
        stream >> y;
        stream >> type;
        trapData.append({x, y, type});
    }

    qsizetype decorCount = 0;
    stream >> decorCount;

    for (int i = 0; i < decorCount; i++) {
        int x, y;
        DecorType type;
        stream >> x;
        stream >> y;
        stream >> type;
        decorData.append({x, y, type});
    }

    qsizetype treasureCount = 0;
    stream >> treasureCount;

    for (int i = 0; i < treasureCount; i++) {
        int x, y;
        stream >> x;
        stream >> y;
        treasureData.append(QPoint(x, y));
    }

    int bossX, bossY;
    stream >> bossX << bossY;
    bossPosition = QPoint(bossX, bossY);

    int playerStartX, playerStartY;
    stream >> playerStartX << playerStartY;
    playerStart = QPoint(playerStartX, playerStartY);

    return true;
}

