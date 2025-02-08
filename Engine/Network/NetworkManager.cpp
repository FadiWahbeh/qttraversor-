#include "NetworkManager.h"
#include <QDebug>

NetworkManager::NetworkManager(QObject *parent) : QObject(parent), m_role(Client), m_server(nullptr), m_socket(nullptr)
{
}

NetworkManager::~NetworkManager()
{
    if (m_role == Server && m_server) {
        m_server->close();
    } else if (m_socket) {
        m_socket->close();
    }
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

void NetworkManager::joinServer(const QString &host, quint16 port)
{
    if (m_role == Client) {
        m_socket = new QTcpSocket(this);
        connect(m_socket, &QTcpSocket::readyRead, this, &NetworkManager::onDataReceived);
        connect(m_socket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected);

        m_socket->connectToHost(host, port);

        if (m_socket->waitForConnected()) {
            qDebug() << "Connected to server" << host << "on port" << port;
            emit playerConnected();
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
        m_socket = m_server->nextPendingConnection();
        connect(m_socket, &QTcpSocket::readyRead, this, &NetworkManager::onDataReceived);
        connect(m_socket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected);

        qDebug() << "Player connected";
        emit playerConnected();
    }
}

void NetworkManager::onDataReceived()
{
    if (m_socket) {
        QByteArray data = m_socket->readAll();
        qDebug() << "Data received:" << data;
        emit dataReceived(data);
    }
}

void NetworkManager::onDisconnected()
{
    if (m_socket) {
        qDebug() << "Player disconnected";
        emit playerDisconnected();
        m_socket->deleteLater();
        m_socket = nullptr;
    }
}
