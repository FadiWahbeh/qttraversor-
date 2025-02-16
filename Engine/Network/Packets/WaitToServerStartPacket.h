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

        stream << static_cast<quint8>(Packet::WaitToServerStart);

        return data;
    }

    void deserialize(const QByteArray &data) override {
        QDataStream stream(data);
        quint8 packetType;
        stream >> packetType;
    }
};

#endif // WAITTOSERVERSTARTPACKET_H
