#include "message.h"

Message::Message(const std::string& sender,
                 const std::string& receiver,
                 const std::string& content,
                 const std::string& timestamp)
    : sender(sender), receiver(receiver), content(content), timestamp(timestamp) {}

std::string Message::getSender() const {
    return sender;
}

std::string Message::getReceiver() const {
    return receiver;
}

std::string Message::getContent() const {
    return content;
}

std::string Message::getTimestamp() const {
    return timestamp;
}