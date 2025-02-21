#include "MapDataPacket.h"

#include <QDataStream>
#include <QIODevice>
#include <QDebug>

#include "widget.h"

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
    stream.setByteOrder(QDataStream::LittleEndian);

    qsizetype estimatedSize = 50 + (cols * rows * 8) + (trapData.size() * 12) + (decorData.size() * 12) + (treasureData.size() * 8);
    data.reserve(estimatedSize);

    stream << static_cast<quint8>(getType())
           << name;

    if (playerNames.size() < 0) {
        qWarning() << "Erreur : Nombre de joueurs négatif détecté !";
        return QByteArray();
    }

    stream << playerNames.size();
    for (const QString& playerName : std::as_const(playerNames)) {
        stream << playerName;
    }

    if (cols <= 0 || rows <= 0) {
        qWarning() << "Erreur : Dimensions invalides lors de la sérialisation. Cols:" << cols << " Rows:" << rows;
        return QByteArray();
    }

    stream << cols << rows;

    qDebug() << cols << " - " << rows;

    stream << bossPosition.x() << bossPosition.y();
    stream << playerStart.x() << playerStart.y();

    if (trapData.size() < 0) {
        qWarning() << "Erreur : Nombre de pièges négatif détecté !";
        return QByteArray();
    }

    stream << trapData.size();
    for (const TrapInfo& trap : std::as_const(trapData)) {
        stream << trap.x << trap.y << trap.type;
    }

    if (decorData.size() < 0) {
        qWarning() << "Erreur : Nombre de décors négatif détecté !";
        return QByteArray();
    }

    stream << decorData.size();
    for (const DecorInfo& decor : std::as_const(decorData)) {
        stream << decor.x << decor.y << decor.type;
    }

    if (treasureData.size() < 0) {
        qWarning() << "Erreur : Nombre de trésors négatif détecté !";
        return QByteArray();
    }

    stream << treasureData.size();
    for (const QPoint& position : std::as_const(treasureData)) {
        stream << position.x() << position.y();
    }

    for (int j = 0; j < Widget::sceneData.game->getCurrentMap()->getTileData().size(); ++j) {
        const QVector<int>& row = Widget::sceneData.game->getCurrentMap()->getTileData()[j];
        for (int i = 0; i < row.size(); ++i) {
            stream << row[i];
        }
    }

    for (int j = 0; j < collisionData.size(); ++j) {
        const QVector<int>& row = collisionData[j];
        for (int i = 0; i < row.size(); ++i) {
            stream << row[i];
        }
    }

    if (stream.status() != QDataStream::Ok) {
        qWarning() << "Erreur : Problème rencontré lors de la sérialisation.";
        return QByteArray();
    }

    return data;
}


bool MapDataPacket::deserialize(const QByteArray &data) {
    QDataStream stream(data);
    stream.setByteOrder(QDataStream::LittleEndian);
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

    qDebug() << playerNames;

    stream >> cols >> rows;

    if (cols <= 0 || rows <= 0) {
        qWarning() << "Erreur : Dimensions invalides (" << cols << "x" << rows << ")";
        return false;
    }

    qDebug() << cols << " - " << rows;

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

    tileData.resize(rows);
    collisionData.resize(rows);

    for (int j = 0; j < rows; ++j) {
        tileData[j].resize(cols);
        collisionData[j].resize(cols);
    }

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

    return true;
}
