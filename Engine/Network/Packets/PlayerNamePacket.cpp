#include "PlayerNamePacket.h"

#include <QDataStream>
#include <QIODevice>

PlayerNamePacket::PlayerNamePacket(const QString &playerName)
    : m_playerName(playerName) {}

QByteArray PlayerNamePacket::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);

    stream << static_cast<quint8>(getType())
           << m_playerName;

    return data;
}

bool PlayerNamePacket::deserialize(const QByteArray &data) {
    QDataStream stream(data);
    quint8 packetType;
    stream >> packetType;

    if (packetType != getType() || stream.status() != QDataStream::Ok) {
        return false;
    }

    stream >> m_playerName;

    return stream.status() == QDataStream::Ok;
}


QString PlayerNamePacket::getPlayerName() const
{
    return m_playerName;
}
