#include "NetworkManager.h"

#include "Packets/PlayerNamePacket.h"
#include "Packets/StartGamePacket.h"
#include "Packets/MapDataPacket.h"
#include "Packets/WaitToServerStartPacket.h"
#include "Packets/PlayerPosPacket.h"

#include "widget.h"

#include <QDebug>

NetworkManager::NetworkManager(QObject *parent)
    : QObject(parent), m_role(Client), m_state(WaitingPlayers), m_server(nullptr), m_socket(nullptr) {}

NetworkManager::~NetworkManager() {
    if (m_role == Server && m_server) {
        m_server->close();
        delete m_server;
        m_server = nullptr;
    }

    if (m_socket) {
        m_socket->close();
        delete m_socket;
        m_socket = nullptr;
    }

    for (QTcpSocket *client : m_playerNames.values()) {
        if (client) {
            client->close();
            client->deleteLater();
        }
    }

    m_playerNames.clear();
    m_usedNames.clear();
}


void NetworkManager::startServer(quint16 port) {
    if (m_role != Server) {
        qWarning() << "Cannot start server: incorrect role";
        return;
    }

    if (m_server) {
        qWarning() << "Server already running!";
        return;
    }

    m_server = new QTcpServer(this);
    if (!m_server->listen(QHostAddress::Any, port)) {
        qWarning() << "Failed to start server:" << m_server->errorString();
        delete m_server;
        m_server = nullptr;
        return;
    }

    connect(m_server, &QTcpServer::newConnection, this, &NetworkManager::onNewConnection);
    qDebug() << "Server started on port" << port;
}


void NetworkManager::joinServer(const QString &host, quint16 port, const QString &playerName) {
    if (m_role != Client) {
        qWarning() << "Cannot join server: incorrect role";
        return;
    }

    if (m_socket) {
        qWarning() << "Already connected to a server!";
        return;
    }

    m_socket = new QTcpSocket(this);
    connect(m_socket, &QTcpSocket::readyRead, this, &NetworkManager::onDataReceived);
    connect(m_socket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected);

    m_socket->connectToHost(host, port);

    if (!m_socket->waitForConnected(5000)) {
        qWarning() << "Failed to connect to server:" << m_socket->errorString();
        delete m_socket;
        m_socket = nullptr;
        return;
    }

    qDebug() << "Connected to server" << host << "on port" << port;

    PlayerNamePacket namePacket(playerName);
    m_socket->write(namePacket.serialize());
}


void NetworkManager::setRole(Role role) {
    m_role = role;
}

void NetworkManager::onNewConnection() {
    if (m_role != Server || !m_server) {
        qWarning() << "Unexpected new connection";
        return;
    }

    QTcpSocket *clientSocket = m_server->nextPendingConnection();
    if (!clientSocket) {
        qWarning() << "Null client socket received";
        return;
    }

    connect(clientSocket, &QTcpSocket::readyRead, this, &NetworkManager::onDataReceived);
    connect(clientSocket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected);

    qDebug() << "New client connected, waiting for name...";
}


void NetworkManager::onDataReceived() {
    QTcpSocket *senderSocket = qobject_cast<QTcpSocket *>(sender());
    if (!senderSocket) return;

    QByteArray data = senderSocket->readAll();
    if (data.isEmpty()) {
        qWarning() << "Received empty data packet!";
        return;
    }

    QDataStream stream(data);
    quint8 packetType;
    stream >> packetType;

    switch (packetType) {
    case Packet::Type::PlayerName: {
        PlayerNamePacket namePacket;
        if (!namePacket.deserialize(data)) {
            qWarning() << "Invalid PlayerName packet received";
            return;
        }

        QString playerName = namePacket.getPlayerName();
        if (m_usedNames.contains(playerName)) {
            qWarning() << "Rejected duplicate name:" << playerName;
            senderSocket->disconnectFromHost();
            return;
        }

        m_playerNames[playerName] = senderSocket;
        m_usedNames.insert(playerName);
        qDebug() << "Player connected with name:" << playerName;
        emit playerConnected(senderSocket, playerName);
        emit playerCountChanged(m_playerNames.size());

        WaitToServerStartPacket waitToServerStartPacket;
        sendToClient(senderSocket, waitToServerStartPacket);

        break;
    }

    case Packet::Type::WaitToServerStart: {
        WaitToServerStartPacket waitPacket;
        if (!waitPacket.deserialize(data)) {
            qWarning() << "Invalid WaitToServerStart packet received";
            return;
        }

        m_state = WaitServerToStart;
        emit stateChanged(m_state);

        Widget::sceneData.menuManager->switchMenu("WaitingMenu");

        break;
    }

    case Packet::Type::StartGame: {
        StartGamePacket startGamePacket;
        if (!startGamePacket.deserialize(data)) {
            qWarning() << "Invalid StartGame packet received";
            return;
        }

        m_state = InGame;
        Widget::sceneData.game->loadMap(startGamePacket.getMapName());
        Widget::sceneData.game->setPlayers(startGamePacket.getPlayerNames());
        break;
    }

    case Packet::Type::MapData: {
        MapDataPacket mapDataPacket;
        if (!mapDataPacket.deserialize(data)) {
            qWarning() << "Invalid MapData packet received";
            return;
        }

        m_state = InGame;
        Widget::sceneData.game->loadMap(mapDataPacket.getMapName(), mapDataPacket.getTileData(), mapDataPacket.getCollisionData(), mapDataPacket.getPlayerStart());
        Widget::sceneData.game->setPlayers(mapDataPacket.getPlayerNames());
        break;
    }

    case Packet::Type::PlayerPosition: {
        PlayerPosPacket playerPosPacket;
        if (!playerPosPacket.deserialize(data)) {
            qWarning() << "Invalid PlayerPosition packet received";
            return;
        }

        Widget::sceneData.game->setPlayerPos(playerPosPacket.getPlayerName(), playerPosPacket.getPosition());

        if (m_role == Server) {
            sendToAll(playerPosPacket);
        }
        break;
    }

    default:
        qWarning() << "Invalid packet received, type:" << packetType;
    }

    emit dataReceived(senderSocket, data);
}


void NetworkManager::addServerPlayer(const QString &playerName)
{
    if (m_role != Server) {
        qDebug() << "Impossible d'ajouter un joueur serveur : ce n'est pas un serveur.";
        return;
    }

    if (m_usedNames.contains(playerName)) {
        qDebug() << "Le nom du joueur serveur est déjà utilisé :" << playerName;
        return;
    }

    m_playerNames[playerName] = nullptr;
    m_usedNames.insert(playerName);

    qDebug() << "Serveur ajouté en tant que joueur avec le nom :" << playerName;

    m_state = InGame;

    emit playerConnected(nullptr, playerName);
    emit playerCountChanged(m_playerNames.size());
}


void NetworkManager::onDisconnected() {
    QTcpSocket *senderSocket = qobject_cast<QTcpSocket *>(sender());
    if (!senderSocket) return;

    QString playerName = m_playerNames.key(senderSocket, QString());
    if (!playerName.isEmpty()) {
        m_usedNames.remove(playerName);
        m_playerNames.remove(playerName);
    }

    senderSocket->deleteLater();

    qDebug() << "Player" << playerName << "disconnected";
    emit playerDisconnected(senderSocket);
    emit playerCountChanged(m_playerNames.size());
}


void NetworkManager::sendToAll(const Packet &packet) {
    QByteArray data = packet.serialize();
    for (QTcpSocket *client : m_playerNames.values()) {
        if (client && client->state() == QAbstractSocket::ConnectedState) {
            client->write(data);
            client->flush();
        }
    }
}

void NetworkManager::sendPacketToServer(const Packet &packet) {
    if (m_role != Client || !m_socket || m_socket->state() != QAbstractSocket::ConnectedState) {
        qDebug() << "Impossible d'envoyer un paquet : non connecté au serveur.";
        return;
    }

    QByteArray data = packet.serialize();
    m_socket->write(data);
    m_socket->flush();
}

void NetworkManager::sendToClient(QTcpSocket *client, const Packet &packet) {
    if (client && client->state() == QAbstractSocket::ConnectedState) {
        QByteArray data = packet.serialize();
        client->write(data);
        client->flush();
    }
}
