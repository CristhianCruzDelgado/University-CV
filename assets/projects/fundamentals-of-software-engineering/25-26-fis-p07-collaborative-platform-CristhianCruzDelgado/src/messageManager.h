#ifndef MESSAGE_MANAGER_H
#define MESSAGE_MANAGER_H

#include "message.h"
#include <vector>
#include <string>

class MessageManager {
private:
    std::string messagesFile = "messages.json";
    std::vector<Message> messages;

    void loadMessages();
    void saveMessages();

public:
    MessageManager();

    void sendMessage(const Message& message);
    std::vector<Message> getReceivedMessages(const std::string& username);
    std::vector<Message> getSentMessages(const std::string& username);
    void showUserMessages(const std::string& username);
    std::string getCurrentTimestamp();
};

#endif