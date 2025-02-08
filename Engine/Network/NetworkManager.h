#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QHostAddress>

class NetworkManager : public QObject
{
    Q_OBJECT

public:
    enum Role { Server, Client };

    explicit NetworkManager(QObject *parent = nullptr);
    ~NetworkManager();

    void startServer(quint16 port);
    void joinServer(const QString &host, quint16 port);
    void setRole(Role role);

signals:
    void playerConnected();
    void playerDisconnected();
    void dataReceived(const QByteArray &data);

private slots:
    void onNewConnection();
    void onDataReceived();
    void onDisconnected();

private:
    Role m_role;
    QTcpServer *m_server;
    QTcpSocket *m_socket;
};

#endif // NETWORKMANAGER_H
