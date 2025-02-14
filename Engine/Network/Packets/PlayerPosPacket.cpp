#include "PlayerPosPacket.h"

#include <QDataStream>
#include <QIODevice>

PlayerPosPacket::PlayerPosPacket(const QString& playerName, const QPointF& position)
    : playerName(playerName), position(position) {}

QByteArray PlayerPosPacket::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);

    stream << static_cast<quint8>(Packet::PlayerPosition) << playerName << position.x() << position.y();

    return data;
}

void PlayerPosPacket::deserialize(const QByteArray &data) {
    QDataStream stream(data);
    quint8 type;
    qreal x, y;
    stream >> type >> playerName >> x >> y;
    position = QPointF(x, y);
}
