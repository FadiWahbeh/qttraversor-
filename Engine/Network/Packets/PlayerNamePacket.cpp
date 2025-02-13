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
    stream << quint8(Type::PlayerName) << m_playerName;
    return data;
}

void PlayerNamePacket::deserialize(const QByteArray &data)
{
    QDataStream stream(data);
    quint8 type;
    stream >> type >> m_playerName;
}

QString PlayerNamePacket::getPlayerName() const
{
    return m_playerName;
}
