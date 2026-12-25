#include <stdexcept>
#include <sockpp/tcp_acceptor.h>
#include <sockpp/tcp_connector.h>
#include "Socket.h"
using namespace std;

Socket::Socket(int port_){
    if ((port_ < 1) || (port_ > 65535)){
        throw invalid_argument("Значение порта должно быть от 1 до 65535");
    }
    port = port_;
}

void Socket::start_server(){
    sockpp::tcp_acceptor acc(port);
    if (!acc){
        throw runtime_error("Невозможно запустить сервер");
    }

    sock = acc.accept();
    if (!sock){
        throw runtime_error("Невозможно принять подключчение клиента");
    }

}

void Socket::connect_server(){
    sockpp::tcp_connector conn;
    if (!conn.connect(sockpp::inet_address("localhost", port))){
        throw runtime_error("Невозможно подключиться к серверу");
    }

    sock = move(conn);
}

void Socket::send_data(double data){
    auto number = sock.write_n(&data, sizeof(data));
    if (number == -1){
        throw runtime_error("Не удалось передать данные");
    }
}

double Socket::receive_data(){
    double data = 0;
    auto number = sock.read_n(&data, sizeof(data));
    if (number != sizeof(data)){
        throw runtime_error("Не удалось получить данные");
    }
    return data;
}