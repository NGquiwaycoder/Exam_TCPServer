#include "server.h"

Server::Server(QObject *parent) : QTcpServer(parent) {}
void Server::startServer() {
    if (this->listen(QHostAddress::Any, 12345)) {
        qDebug() << "Auction Server started on port 12345...";
    } else {
        qDebug() << "Server could not start!";
    }
}

void Server::broadcastMessage(const QString &message) {
    for (QTcpSocket* client : clients) {
        client->write(message.toUtf8() + "\r\n");
    }
}

void Server::incomingConnection(qintptr socketDescriptor) {
    QTcpSocket *socket = new QTcpSocket();
    socket->setSocketDescriptor(socketDescriptor);

    if (clients.size() >= maxClients) {
        socket->write("Server full.\r\n");
        socket->disconnectFromHost(); 
        return;
    }

    clients.append(socket);
    
    socket->write("Welcome to Server\n");

    QString statusMsg = QString("Current clients connected: %1/%2").arg(clients.size()).arg(maxClients);
    broadcastMessage(statusMsg);
    qDebug() << statusMsg; 


    connect(socket, &QTcpSocket::readyRead, [this, socket]() {
        QString data = QString::fromUtf8(socket->readAll()).trimmed();
        processClientMessage(socket, data); 
    });

    connect(socket, &QTcpSocket::disconnected, [this, socket]() {
        clients.removeAll(socket);
        bids.remove(socket);
        socket->deleteLater();
        broadcastMessage(QString("A client left. Current clients: %1").arg(clients.size()));
    });
}




void Server::processClientMessage(QTcpSocket* socket, const QString &msg) {

    if (msg.toLower() == "n" || msg == "нет") {
        socket->write("Goodbye!\n");
        socket->disconnectFromHost();
        return;
    }
    if (msg.toLower() == "y" || msg == "да") {
        socket->write("Setted up for next round.\n");
        return;
    }


    bool isNumber;
    int bidValue = msg.toInt(&isNumber);
    if (isNumber) {
        bids[socket] = bidValue; 
        qDebug() << "Client" << socket->socketDescriptor() << "bidded: " << bidValue;
        

        if (bids.size() == clients.size() && clients.size() == maxClients) {
            endAuction(); 
        }
    }
}

void Server::endAuction() {
    QTcpSocket* winner = nullptr;
    int maxBid = -1;

    for (auto it = bids.begin(); it != bids.end(); ++it) {
        if (it.value() > maxBid) {
            maxBid = it.value();
            winner = it.key();
        }
    }

    if (winner) {
        QString winMsg = QString("Auction Ended! Winner ID: %1 with Bid: %2")
                         .arg(winner->socketDescriptor()).arg(maxBid);
        broadcastMessage(winMsg); 
        qDebug() << winMsg;
    }
    bids.clear();

    broadcastMessage("будете участвовать еще? (y/n)");
}

