#ifndef SENDPOSITIONPACKET_H
#define SENDPOSITIONPACKET_H

#include "Engine/Network/Packet.h"

#include <QString>
#include <QDataStream>
#include <QIODevice>
#include <QDebug>
#include <QPoint>

class SendPositionPacket : public Packet
{
public:
    SendPositionPacket(const QString& playerName = "", QPointF position = {0, 0}): playerName(playerName), position(position) {}

    Type getType() const override { return Packet::Type::PlayerPosition; }

    QByteArray serialize() const override {
        QByteArray data;
        QDataStream stream(&data, QIODevice::WriteOnly);

        stream << static_cast<quint8>(Packet::PlayerPosition) << playerName << position.x() << position.y();

        return data;
    }

    void deserialize(const QByteArray &data) override {
        QDataStream stream(data);
        quint8 type;
        qreal x, y;
        stream >> type >> playerName >> x >> y;
        position = QPointF(x, y);
    }

    QString getPlayerName() const { return playerName; }
    QPointF getPosition() const { return position; }

private:
    QString playerName;
    QPointF position;
};

#endif // SENDPOSITIONPACKET_H
