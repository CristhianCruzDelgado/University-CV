//****************************************************************************
//                         NETWORKS AND DISTRIBUTED SYSTEMS
//                      
//                     2nd year, Bachelor's Degree in Computer Engineering
//                       
//                   Gemini Protocol Connection Handler
// 
//****************************************************************************

#include <cstring>
#include <unistd.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <dirent.h>
#include <sys/stat.h>
#include "GeminiConnection.h"
#include <sys/socket.h>
#include "common.h"

GeminiConnection::GeminiConnection(int socket, bool use_tls) 
    : socket_fd(socket), use_tls(use_tls), tls_context(nullptr), ssl(nullptr) {
    
    // Initialize TLS context if use_tls is true
    // This requires OpenSSL library
    if (use_tls) {
        SSL_load_error_strings();
        OpenSSL_add_ssl_algorithms();
        
        const SSL_METHOD *method = TLS_server_method();
        tls_context = SSL_CTX_new(method);

        if (tls_context == nullptr) {
            errexit("Cannot create SSL context: %s\n", strerror(errno));
        }
        
        if (SSL_CTX_use_certificate_file(tls_context, "cert.pem", SSL_FILETYPE_PEM) <= 0 ||
            SSL_CTX_use_PrivateKey_file(tls_context, "key.pem", SSL_FILETYPE_PEM) <= 0) {
            errexit("Cannot load certificate or private key: %s\n", strerror(errno));
        }
        
        ssl = SSL_new(tls_context);
        SSL_set_fd(ssl, socket_fd);
        
        if (SSL_accept(ssl) <= 0) {
            ERR_print_errors_fp(stderr);
        }
    }
}

GeminiConnection::~GeminiConnection() {
    // Clean up TLS context if it was initialized
    if (ssl != nullptr) {
        SSL_shutdown(ssl);
        SSL_free(ssl);
    }
    if (tls_context != nullptr) {
        SSL_CTX_free(tls_context);
    }
    close(socket_fd);
}

// Read the URL from the client
// Format: <URL><CR><LF>
// Maximum URL size is MAX_URL_SIZE (1024 bytes)
// Returns the URL string (without CR+LF)
std::string GeminiConnection::read_url(bool& too_long) {

    std::string url = "";
    char buffer[1];
    
    while (true) {
        int bytes_read = 0;

        if (use_tls && ssl != nullptr) {
            bytes_read = SSL_read(ssl, buffer, 1);
        } else {
            bytes_read = read(socket_fd, buffer, 1);
        }

        if (bytes_read <= 0) {
            break;
        }

        char c = buffer[0];

        // Read from socket_fd until \r\n is found
        if (c == '\n') {
            if (!url.empty() && url.back() == '\r') {
                url.pop_back();
            }
            break;
        }

        url += c;

        // Validate URL length
        if (url.length() > MAX_URL_SIZE) {
            too_long = true;
            break;
        }
    }

    // Return the URL string (without \r\n)
    return url;
}

// Parse a Gemini URL and extract the path component
// Format: gemini://hostname[:port]/path
// Example: "gemini://localhost/index.gmi" -> "/index.gmi"
// Example: "gemini://example.com:1965/docs/file.txt" -> "/docs/file.txt"
std::string GeminiConnection::parse_url_path(const std::string& url) {

    // Check if URL starts with "gemini://"
    std::string prefix = "gemini://";
    if (url.rfind(prefix, 0) != 0) {
        return ""; 
    }
    
    // Find the first "/" after the hostname
    std::string rest = url.substr(prefix.length());
    size_t first_slash = rest.find('/');
    std::string path;

    if (first_slash == std::string::npos) {
        path = "/";                      // If no path, return "/"
    } else {
        path = rest.substr(first_slash); // Extract and return the path
    }
    
    // Validate the path using is_safe_path()
    if (!is_safe_path(path)) {
        return "";
    }
    
    return path;
}

// Send a Gemini response header
// Format: <STATUS><SPACE><META><CR><LF>
// Example: "20 text/gemini\r\n"
void GeminiConnection::send_header(int status, const std::string& meta) {

    std::ostringstream header;
    header << status << " " << meta << "\r\n";
    std::string header_str = header.str();
    
    if (use_tls && ssl != nullptr) {
        SSL_write(ssl, header_str.c_str(), header_str.length());
    } else {
        send(socket_fd, header_str.c_str(), header_str.length(), 0);
    }
}

// Send a file to the client with appropriate Gemini header
void GeminiConnection::send_file(const std::string& path) {

    // Open the file
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        send_header(GeminiStatus::NOT_FOUND, "File not found");
        return;
    }
    
    // Get MIME type using get_mime_type()
    std::string mime_type = get_mime_type(path);
    
    // Send header: "20 <mime_type>\r\n"
    send_header(GeminiStatus::SUCCESS, mime_type);
    
    // Read file in chunks and send via socket (or ssl)
    char buffer[1024];

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        if (use_tls && ssl != nullptr) {
            SSL_write(ssl, buffer, file.gcount());
        } else {
            send(socket_fd, buffer, file.gcount(), 0);
        }
    }
    
    // Close file when done
    file.close();
}

// Send a directory listing in gemtext format
// Gemtext format for links: "=> <URL> <DISPLAY_TEXT>"
// Example: "=> /docs/file.txt File.txt"
void GeminiConnection::send_directory(const std::string& path) {

    struct stat buffer;
    if (stat(path.c_str(), &buffer) != 0) {
        send_header(GeminiStatus::PERMANENT_FAILURE, "Not found");
        return;
    }

    // Send header: "20 text/gemini\r\n"
    send_header(GeminiStatus::SUCCESS, "text/gemini");
    
    // Send title: "# Directory listing\n\n"
    std::string title = "# Directory listing\n\n";
    if (use_tls && ssl != nullptr) {
        SSL_write(ssl, title.c_str(), title.length());
    } else {
        send(socket_fd, title.c_str(), title.length(), 0);
    }
    
    // Open directory using opendir()
    DIR *dir = opendir(path.c_str());

    if (dir == nullptr) {
        send_header(GeminiStatus::TEMPORARY_FAILURE, "Cannot open directory");
        return;
    }
    
    // Read directory entries using readdir()
    struct dirent *entry;

    while ((entry = readdir(dir)) != nullptr) {

        std::string name = entry->d_name;
        
        // Skip "." and ".."
        if (name == "." || name == "..") {
            continue;
        }
        
        // Format as gemtext link: "=> /<path>/<name> <name>\n"
        std::string full_path = path;

        if (full_path.back() != '/') {
            full_path += "/";
        }

        full_path += name;

        std::string url_path = path_to_url(full_path);
        
        // Add "/" suffix for directories
        struct stat entry_stat;
        if (stat(full_path.c_str(), &entry_stat) == 0 && S_ISDIR(entry_stat.st_mode)) {
            url_path += "/";
        }
        
        if (url_path.length() >= 2 && url_path[0] == '/' && url_path[1] == '/') {
            url_path.erase(0, 1);
        }

        std::string line = "=> " + url_path + " " + name + "\n";
        
        // Send line to client
        if (use_tls && ssl != nullptr) {
            SSL_write(ssl, line.c_str(), line.length());
        } else {
            send(socket_fd, line.c_str(), line.length(), 0);
        }
    }
    
    // Close directory
    closedir(dir);
}

// Convert filesystem path to URL path
std::string GeminiConnection::path_to_url(const std::string& path) {
    if (path.empty()) {
        return "/";
    }
    
    std::string result = path;
    
    // Clean up relative path markers
    if (result.rfind("./", 0) == 0) {
        result = result.substr(1); 
    }
    
    // Ensure it starts with /
    if (result[0] != '/') {
        result = "/" + result;
    }
    
    return result;
}

// Main request handler
void GeminiConnection::handle_request() {
    bool too_long = false;

    // Read the URL from the client
    std::string url = read_url(too_long);
    
    // Check URL length (Gemini spec: max 1024 bytes)
    if (too_long) {
        send_header(GeminiStatus::BAD_REQUEST, "URL too long");
        return;
    }
    
    // Parse the URL to get the path
    std::string path = parse_url_path(url);
    
    // Validate the path
    if (path.empty()) {
        send_header(GeminiStatus::BAD_REQUEST, "Invalid path");
        return;
    }
    
    // Convert to filesystem path (prepend current directory)
    std::string fs_path = "." + path;
    
    // Check if path exists and determine type
    if (is_directory(fs_path)) {
        send_directory(fs_path);
    } else if (is_regular_file(fs_path)) {
        send_file(fs_path);
    } else {
        send_header(GeminiStatus::NOT_FOUND, "Not found");
    }
}
