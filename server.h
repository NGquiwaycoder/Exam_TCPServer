#ifndef SERVER_H
#define SERVER_H

#include <QTcpServer>
#include <QTcpSocket>
#include <QList>
#include <QMap>

class Server : public QTcpServer {
    Q_OBJECT
public:
    explicit Server(QObject *parent = nullptr);
    void startServer(); 

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private:
    QList<QTcpSocket*> clients;      
    QMap<QTcpSocket*, int> bids;     
    int maxClients = 6;              
    void broadcastMessage(const QString &message);                     
    void processClientMessage(QTcpSocket* socket, const QString &msg); 
    void endAuction();                                                 
};

#endif // SERVER_H