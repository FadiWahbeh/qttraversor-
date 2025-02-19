#include "PlayerPosPacket.h"

#include <QDataStream>
#include <QIODevice>

PlayerPosPacket::PlayerPosPacket(const QString& playerName, const QPointF& position)
    : playerName(playerName), position(position) {}

QByteArray PlayerPosPacket::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);

    stream << static_cast<quint8>(getType())
           << playerName
           << position.x()
           << position.y();

    return data;
}

bool PlayerPosPacket::deserialize(const QByteArray &data) {
    QDataStream stream(data);
    quint8 packetType;
    qreal x, y;

    stream >> packetType;
    //if (packetType != getType() || stream.status() != QDataStream::Ok) {
        //return false;
    //}

    stream >> playerName >> x >> y;
    //if (stream.status() != QDataStream::Ok) {
        //return false;
    //}

    position = QPointF(x, y);
    return true;
}
