#include "PlayerNamePacket.h"

#include "Engine/Network/Packet.h"

#include <QDataStream>
#include <QIODevice>

PlayerNamePacket::PlayerNamePacket(const QString &playerName)
    : m_playerName(playerName) {}

QByteArray PlayerNamePacket::serialize() const
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);

    stream << static_cast<quint8>(Packet::PlayerName);
    stream << m_playerName;

    return data;
}

void PlayerNamePacket::deserialize(const QByteArray &data)
{
    QDataStream stream(data);
    quint8 packetType;
    stream >> packetType;

    if (packetType == Packet::PlayerName) {
        stream >> m_playerName;
    }
}

QString PlayerNamePacket::getPlayerName() const
{
    return m_playerName;
}
