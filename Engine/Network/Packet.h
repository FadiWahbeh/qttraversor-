#ifndef PACKET_H
#define PACKET_H

#include <QByteArray>
#include <QDataStream>

class Packet
{
public:
    enum Type {
        PlayerPosition = 1,
        PlayerName,
        WaitToServerStart,
        StartGame,
        MapData,
        MapDataReceived
    };

    virtual ~Packet() = default;

    virtual Type getType() const = 0;
    virtual QByteArray serialize() const = 0;
    virtual void deserialize(const QByteArray &data) = 0;

    //static Packet* createPacket(Type type, const QByteArray &data);
};

#endif // PACKET_H
