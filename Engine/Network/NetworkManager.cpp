#include "NetworkManager.h"

#include "Packets/PlayerNamePacket.h"

#include <QDebug>

NetworkManager::NetworkManager(QObject *parent) : QObject(parent), m_role(Client), m_state(WaitingPlayers), m_server(nullptr), m_socket(nullptr)
{
}

NetworkManager::~NetworkManager()
{
    if (m_role == Server && m_server) {
        m_server->close();
        delete m_server;
    }

    if (m_socket) {
        m_socket->close();
        delete m_socket;
    }

    for (QTcpSocket *client : m_clients) {
        client->close();
        client->deleteLater();
    }
    m_clients.clear();
}

void NetworkManager::startServer(quint16 port)
{
    if (m_role == Server) {
        m_server = new QTcpServer(this);
        if (!m_server->listen(QHostAddress::Any, port)) {
            qDebug() << "Unable to start server:" << m_server->errorString();
            return;
        }

        connect(m_server, &QTcpServer::newConnection, this, &NetworkManager::onNewConnection);
        qDebug() << "Server started on port" << port;
    }
}

void NetworkManager::joinServer(const QString &host, quint16 port, const QString &playerName)
{
    if (m_role == Client) {
        m_socket = new QTcpSocket(this);
        connect(m_socket, &QTcpSocket::readyRead, this, &NetworkManager::onDataReceived);
        connect(m_socket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected);

        m_socket->connectToHost(host, port);

        if (m_socket->waitForConnected()) {
            qDebug() << "Connected to server" << host << "on port" << port;
            emit playerConnected(m_socket);

            PlayerNamePacket namePacket(playerName);
            m_socket->write(namePacket.serialize());
        } else {
            qDebug() << "Failed to connect to server:" << m_socket->errorString();
        }
    }
}

void NetworkManager::setRole(Role role)
{
    m_role = role;
}

void NetworkManager::onNewConnection()
{
    if (m_role == Server && m_server) {
        QTcpSocket *clientSocket = m_server->nextPendingConnection();
        connect(clientSocket, &QTcpSocket::readyRead, this, &NetworkManager::onDataReceived);
        connect(clientSocket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected);

        m_clients.append(clientSocket);
        qDebug() << "Player connected, total clients:" << m_clients.size();
        emit playerConnected(clientSocket);
    }
}

void NetworkManager::onDataReceived()
{
    QTcpSocket *senderSocket = qobject_cast<QTcpSocket *>(sender());
    if (senderSocket && m_socket) {
        QByteArray data = m_socket->readAll();
        QDataStream stream(data);
        quint8 packetType;
        stream >> packetType;

        if (packetType == Packet::Type::PlayerName) {
            PlayerNamePacket namePacket;
            namePacket.deserialize(data);

            QString playerName = namePacket.getPlayerName();
            m_playerNames[playerName] = m_socket;

            qDebug() << "Player connected with name:" << playerName;
        }

        emit dataReceived(senderSocket, data);
    }
}

void NetworkManager::onDisconnected()
{
    QTcpSocket *senderSocket = qobject_cast<QTcpSocket *>(sender());
    if (senderSocket) {
        m_clients.removeAll(senderSocket);
        senderSocket->deleteLater();
        if (m_role == Server) {
            qDebug() << "Player disconnected, total clients:" << m_clients.size();
        } else {
            qDebug() << "Player disconnected";
        }
        emit playerDisconnected(senderSocket);
    }
}

void NetworkManager::sendToAll(const Packet &packet)
{
    QByteArray data = packet.serialize();
    for (QTcpSocket *client : m_clients) {
        if (client && client->state() == QAbstractSocket::ConnectedState) {
            client->write(data);
            client->flush();
        }
    }
}

void NetworkManager::sendToClient(QTcpSocket *client, const Packet &packet)
{
    if (client && client->state() == QAbstractSocket::ConnectedState) {
        QByteArray data = packet.serialize();
        client->write(data);
        client->flush();
    }
}
