#ifndef STARTGAMEPACKET_H
#define STARTGAMEPACKET_H

#include "Engine/Network/Packet.h"

#include <QString>
#include <QDataStream>
#include <QIODevice>
#include <QDebug>

class StartGamePacket : public Packet
{
public:
    StartGamePacket(const QString& name = "", const QVector<QString>& playerNames = {}) : m_name(name), m_playerNames(playerNames) {}

    Type getType() const override { return Packet::Type::StartGame; }

    QByteArray serialize() const override {
        QByteArray data;
        QDataStream stream(&data, QIODevice::WriteOnly);

        stream << static_cast<quint8>(Packet::StartGame);
        stream << m_name;
        stream << m_playerNames.size();
        for (auto n : m_playerNames) {
            stream << n;
        }

        qDebug() << "Create StartGamePacket with: " << static_cast<quint8>(Packet::StartGame) << " - " << m_name << " - " << m_playerNames.size() << " - " << m_playerNames;

        return data;
    }

    void deserialize(const QByteArray &data) override {
        QDataStream stream(data);

        quint8 packetType;
        stream >> packetType;

        if (packetType != static_cast<quint8>(Packet::StartGame)) {
            qWarning() << "Erreur : mauvais type de paquet reçu pour StartGamePacket. Attendu:"
                       << static_cast<quint8>(Packet::StartGame) << ", Reçu:" << packetType;
            return;
        }

        stream >> m_name;

        qsizetype count;
        stream >> count;

        if (count < 0) {
            qWarning() << "Erreur : nombre de joueurs invalide (" << count << ")";
            return;
        }

        m_playerNames.clear();
        for (qsizetype i = 0; i < count; ++i) {
            QString name;
            stream >> name;
            if (stream.status() != QDataStream::Ok) {
                qWarning() << "Erreur lors de la lecture du nom du joueur à l'index" << i;
                return;
            }
            m_playerNames.append(name);
        }

        qDebug() << "Deserialize StartGamePacket with: " << packetType
                 << " - " << m_name
                 << " - " << count
                 << " - " << m_playerNames;
    }

    const QString& getMapName() { return m_name; }
    const QVector<QString>& getPlayerNames() { return m_playerNames; }

private:
    QString m_name;
    QVector<QString> m_playerNames;
};

#endif // STARTGAMEPACKET_H
