#pragma once
#include <sockpp/tcp_socket.h>

class Socket{
    private:
        sockpp::tcp_socket sock;
        int port;

    public:
        Socket(int port_);

        void start_server();
        void connect_server();
        void send_data(double data_);
        double receive_data();
};