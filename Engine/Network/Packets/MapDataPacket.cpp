#include "MapDataPacket.h"

#include <QDataStream>
#include <QIODevice>
#include <QDebug>

MapDataPacket::MapDataPacket() :
    name(""),
    playerNames({}),
    tileData({{}}),
    collisionData({{}}),
    trapData({}),
    decorData({}),
    treasureData({}),
    bossPosition(QPoint(0, 0)),
    playerStart(QPoint(0, 0)),
    cols(tileData.size()),
    rows(tileData[0].size())
{}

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
    stream.setByteOrder(QDataStream::LittleEndian); // Assurez-vous du bon ordre des octets
    quint8 type;

    if (data.size() < sizeof(type)) {
        qWarning() << "Erreur : paquet trop petit pour contenir un type valide.";
        return false;
    }

    stream >> type;

    if (type != static_cast<quint8>(getType())) {
        qWarning() << "Erreur : mauvais type de paquet reçu pour MapDataPacket. Attendu:"
                   << static_cast<quint8>(getType()) << ", Reçu:" << type;
        return false;
    }

    stream >> name;

    qsizetype count;
    stream >> count;

    if (count < 0) {
        qWarning() << "Erreur : Nombre négatif de joueurs détecté !";
        return false;
    }

    playerNames.clear();
    playerNames.reserve(count);
    for (qsizetype i = 0; i < count; ++i) {
        QString playerName;
        stream >> playerName;
        if (stream.status() != QDataStream::Ok) {
            qWarning() << "Erreur lors de la lecture des noms des joueurs.";
            return false;
        }
        playerNames.append(playerName);
    }

    stream >> cols >> rows;

    if (cols <= 0 || rows <= 0) {
        qWarning() << "Erreur : Dimensions invalides. Cols:" << cols << "Rows:" << rows;
        return false;
    }

    tileData.clear();
    collisionData.clear();
    tileData.resize(rows, QVector<int>(cols, 0));
    collisionData.resize(rows, QVector<int>(cols, 0));

    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < cols; ++i) {
            if (stream.atEnd()) {
                qWarning() << "Erreur : Données incomplètes lors de la lecture de tileData.";
                return false;
            }
            stream >> tileData[j][i];
        }
    }

    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < cols; ++i) {
            if (stream.atEnd()) {
                qWarning() << "Erreur : Données incomplètes lors de la lecture de collisionData.";
                return false;
            }
            stream >> collisionData[j][i];
        }
    }

    qsizetype trapCount = 0;
    stream >> trapCount;

    if (trapCount < 0) {
        qWarning() << "Erreur : Nombre négatif de pièges détecté !";
        return false;
    }

    trapData.clear();
    trapData.reserve(trapCount);
    for (qsizetype i = 0; i < trapCount; i++) {
        int x, y;
        TrapType type;
        stream >> x >> y >> type;

        if (stream.status() != QDataStream::Ok) {
            qWarning() << "Erreur lors de la lecture des pièges.";
            return false;
        }

        trapData.append({x, y, type});
    }

    qsizetype decorCount = 0;
    stream >> decorCount;

    if (decorCount < 0) {
        qWarning() << "Erreur : Nombre négatif de décors détecté !";
        return false;
    }

    decorData.clear();
    decorData.reserve(decorCount);
    for (qsizetype i = 0; i < decorCount; i++) {
        int x, y;
        DecorType type;
        stream >> x >> y >> type;

        if (stream.status() != QDataStream::Ok) {
            qWarning() << "Erreur lors de la lecture des décors.";
            return false;
        }

        decorData.append({x, y, type});
    }

    qsizetype treasureCount = 0;
    stream >> treasureCount;

    if (treasureCount < 0) {
        qWarning() << "Erreur : Nombre négatif de trésors détecté !";
        return false;
    }

    treasureData.clear();
    treasureData.reserve(treasureCount);
    for (qsizetype i = 0; i < treasureCount; i++) {
        int x, y;
        stream >> x >> y;

        if (stream.status() != QDataStream::Ok) {
            qWarning() << "Erreur lors de la lecture des trésors.";
            return false;
        }

        treasureData.append(QPoint(x, y));
    }

    int bossX, bossY;
    stream >> bossX >> bossY;
    if (stream.status() != QDataStream::Ok) {
        qWarning() << "Erreur lors de la lecture de la position du boss.";
        return false;
    }
    bossPosition = QPoint(bossX, bossY);

    int playerStartX, playerStartY;
    stream >> playerStartX >> playerStartY;
    if (stream.status() != QDataStream::Ok) {
        qWarning() << "Erreur lors de la lecture de la position de départ du joueur.";
        return false;
    }
    playerStart = QPoint(playerStartX, playerStartY);

    return true;
}


