#ifndef WAITTOSERVERSTARTPACKET_H
#define WAITTOSERVERSTARTPACKET_H

#include "Engine/Network/Packet.h"

#include <QString>
#include <QDataStream>
#include <QIODevice>

class WaitToServerStartPacket : public Packet
{
public:
    WaitToServerStartPacket() {}

    Type getType() const override { return Packet::Type::WaitToServerStart; }

    QByteArray serialize() const override {
        QByteArray data;
        QDataStream stream(&data, QIODevice::WriteOnly);

        stream << static_cast<quint8>(getType());

        return data;
    }

    bool deserialize(const QByteArray &data) override {
        QDataStream stream(data);
        quint8 packetType;
        stream >> packetType;

        if (packetType != static_cast<quint8>(getType())) {
            return false;
        }

        return true;
    }
};

#endif // WAITTOSERVERSTARTPACKET_H
