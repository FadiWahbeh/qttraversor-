#include "PlayerPosPacket.h"

#include <QIODevice>

PlayerPosPacket::PlayerPosPacket(QString playerName, QPointF position)
    : playerName(playerName), position(position) {}

QByteArray PlayerPosPacket::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream << static_cast<qint32>(getType()) << playerName << position.x() << position.y();
    return data;
}

void PlayerPosPacket::deserialize(const QByteArray &data) {
    QDataStream stream(data);
    qint32 type;
    qreal x, y;
    stream >> type >> playerName >> x >> y;
    position = QPointF(x, y);
}
