#ifndef MAPDATARECEIVEDPACKET_H
#define MAPDATARECEIVEDPACKET_H

#include "Engine/Network/Packet.h"

#include <QString>
#include <QDataStream>
#include <QIODevice>
#include <QDebug>

class MapDataReceived : public Packet
{
public:
    MapDataReceived() {}

    Type getType() const override { return Packet::Type::MapDataReceived; }

    QByteArray serialize() const override {
        QByteArray data;
        QDataStream stream(&data, QIODevice::WriteOnly);

        stream << static_cast<quint8>(getType());

        return data;
    }

    void deserialize(const QByteArray &data) override {
        QDataStream stream(data);
        quint8 type;

        stream >> type;
    }
};

#endif // MAPDATARECEIVEDPACKET_H
