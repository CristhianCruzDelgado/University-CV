//****************************************************************************
//                         NETWORKS AND DISTRIBUTED SYSTEMS
//                      
//                     2nd year, Bachelor's Degree in Computer Engineering
//                       
//                   Base class for protocol servers
// 
//****************************************************************************

#include <cerrno>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include "common.h"
#include "ProtocolServer.h"

// This function should create a TCP socket, bind it to the specified port,
// and start listening for connections.
// If port is 0, the OS will assign a random available port.
// The function should return the socket descriptor.
std::pair<int, int> define_socket_TCP(int port) {
    // Create socket using socket()
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        errexit("Cannot create socket: %s\n", strerror(errno));
        return std::make_pair(-1, -1);
    }

    // Allows quick port reuse
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        errexit("Cannot set SO_REUSEADDR: %s\n", strerror(errno));
        close(server_fd);
        return std::make_pair(-1, -1);
    }

    // Configures address structure
    struct sockaddr_in address;
    std::memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    // Bind socket to port using bind()
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        errexit("Cannot bind to port %i: %s\n", port, strerror(errno));
        close(server_fd);
        return std::make_pair(-1, -1);
    }

    // Start listening using listen()
    if (listen(server_fd, 5) < 0) {
        errexit("Error in listen: %s\n", strerror(errno));
        close(server_fd);
        return std::make_pair(-1, -1);
    }

    // If port was 0, retrieve the assigned port using getsockname()
    int assigned_port = port;
    if (port == 0) {
        struct sockaddr_in assigned_address;
        socklen_t address_len = sizeof(assigned_address);
        if (getsockname(server_fd, (struct sockaddr*)&assigned_address, &address_len) < 0) {
            errexit("Cannot get socket name: %s\n", strerror(errno));
            close(server_fd);
            return std::make_pair(-1, -1);
        }
        assigned_port = ntohs(assigned_address.sin_port);
    }

    return std::make_pair(server_fd, assigned_port);
}

ProtocolServer::ProtocolServer(int port) : port(port), msock(-1), should_stop(false) {
}

ProtocolServer::~ProtocolServer() {
    stop();
}

void ProtocolServer::stop() {
    should_stop = true;
    if (msock >= 0) {
        shutdown(msock, SHUT_RDWR);
        close(msock);
        msock = -1;
    }
}
