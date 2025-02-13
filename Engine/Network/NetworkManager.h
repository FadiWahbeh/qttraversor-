#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QHostAddress>
#include <QMap>

#include "Packet.h"

class NetworkManager : public QObject
{
    Q_OBJECT

public:
    enum Role { Server, Client };
    enum State { WaitingPlayers, InGame };

    explicit NetworkManager(QObject *parent = nullptr);
    ~NetworkManager();

    void startServer(quint16 port);
    void joinServer(const QString &host, quint16 port, const QString &playerName);
    void setRole(Role role);
    void sendToAll(const Packet &packet);
    void sendToClient(QTcpSocket *client, const Packet &packet);

signals:
    void playerConnected(QTcpSocket *client);
    void playerDisconnected(QTcpSocket *client);
    void dataReceived(QTcpSocket *client, const QByteArray &data);
    void playerNameReceived(QTcpSocket *client, const QString &name);

private slots:
    void onNewConnection();
    void onDataReceived();
    void onDisconnected();

private:
    Role m_role;
    State m_state;
    QTcpServer *m_server;
    QTcpSocket *m_socket;
    QList<QTcpSocket*> m_clients;
    QMap<QString, QTcpSocket*> m_playerNames;
};

#endif // NETWORKMANAGER_H
