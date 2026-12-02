//****************************************************************************
//                         NETWORKS AND DISTRIBUTED SYSTEMS
//                      
//                     2nd year, Bachelor's Degree in Computer Engineering
//                       
//                   Gopher Protocol Connection Handler
//                   RFC 1436
// 
//****************************************************************************

#include <cstring>
#include <unistd.h>
#include <iostream>
#include <fstream>
#include <dirent.h>
#include <sys/stat.h>
#include "GopherConnection.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include "common.h"

GopherConnection::GopherConnection(int socket) : socket_fd(socket), port(7070) {
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    if (getsockname(socket_fd, (struct sockaddr*)&addr, &addr_len) == 0) {
        port = ntohs(addr.sin_port);
    }
}



GopherConnection::~GopherConnection() {
    if (socket_fd >= 0) {
        close(socket_fd);
    }
}

std::string GopherConnection::read_selector() {
    char buffer[MAX_SELECTOR_SIZE];
    memset(buffer, 0, MAX_SELECTOR_SIZE);
    size_t total_read = 0;
    char c;

    while (total_read < (size_t)MAX_SELECTOR_SIZE - 1) {
        ssize_t n = recv(socket_fd, &c, 1, 0);
        
        if (n <= 0) break; 

        if (c == '\n') break;
        if (c != '\r') {
            buffer[total_read++] = c;
        }
    }
    return std::string(buffer, total_read);
}

std::string GopherConnection::selector_to_path(const std::string& selector) {
    if (!is_safe_path(selector)) {
        return "";
    }

    if (selector.empty() || selector == "/") {
        return ".";
    }

    if (selector[0] == '/') {
        return "." + selector;
    }
    return "./" + selector;
}

void GopherConnection::send_file(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    
    if (!file.is_open()) {
        send_error("File not found or access denied");
        return;
    }

    char buffer[4096];
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        if (send(socket_fd, buffer, file.gcount(), 0) < 0) {
            break;
        }
    }
    file.close();
}

void GopherConnection::send_directory(const std::string& path) {
    DIR* dir = opendir(path.c_str());
    if (dir == nullptr) {
        send_error("Could not open directory");
        return;
    }

    struct dirent* entry;
    std::string host = "localhost";
    std::string port_str = std::to_string(this->port);

    while ((entry = readdir(dir)) != nullptr) {
        std::string name = entry->d_name;

        if (name[0] == '.') continue;

        std::string full_path = path + "/" + name;
        bool is_dir = is_directory(full_path);
        char type = get_gopher_type(full_path, is_dir);

        std::string selector = full_path;
        if (selector.size() >= 1 && selector[0] == '.') {
            selector.erase(0, 1);
        }

        std::string line = type + name + "\t" + selector + "\t" + host + "\t" + port_str + "\r\n";
        send(socket_fd, line.c_str(), line.length(), 0);
    }

    std::string end_msg = ".\r\n";
    send(socket_fd, end_msg.c_str(), end_msg.length(), 0);
    closedir(dir);
}

void GopherConnection::send_error(const std::string& message) {
    // Type '3' marks an error in the Gopher protocol
    std::string error_line = "3" + message + "\terror\terror\t0\r\n";
    send(socket_fd, error_line.c_str(), error_line.length(), 0);
}

void GopherConnection::handle_request() {
    std::string selector = read_selector();
    
    if (!is_safe_path(selector)) {
        send_error("Invalid selector (directory traversal detected)");
        return;
    }
    
    std::string path = selector_to_path(selector);
    
    if (is_directory(path)) {
        send_directory(path);
    } else if (is_regular_file(path)) {
        send_file(path);
    } else {
        send_error("File or directory not found");
    }
}