#ifndef MESSAGE_H
#define MESSAGE_H

#include <string>
#include <ctime>

class Message {
private:
    std::string sender;
    std::string receiver;
    std::string content;
    std::string timestamp;

public:
    Message(const std::string& sender,
            const std::string& receiver,
            const std::string& content,
            const std::string& timestamp);

    // Getters
    std::string getSender() const;
    std::string getReceiver() const;
    std::string getContent() const;
    std::string getTimestamp() const;
};

#endif