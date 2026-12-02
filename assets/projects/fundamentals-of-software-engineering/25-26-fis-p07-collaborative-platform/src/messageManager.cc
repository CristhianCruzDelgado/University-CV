#include "messageManager.h"
#include <fstream>
#include <iostream>
#include "json.hpp"

using json = nlohmann::json;

MessageManager::MessageManager() {
    loadMessages();
}

void MessageManager::loadMessages() {
    std::ifstream file(messagesFile);
    if (!file.is_open()) return;

    try {
        json j;
        file >> j;
        messages.clear();
        for (const auto& item : j) {
            messages.emplace_back(item["sender"], item["receiver"], item["content"], item["timestamp"]);
        }
    } catch (...) {
        messages.clear();
    }
}

void MessageManager::saveMessages() {
    json j;
    for (const auto& m : messages) {
        j.push_back({
            {"sender", m.getSender()},
            {"receiver", m.getReceiver()},
            {"content", m.getContent()},
            {"timestamp", m.getTimestamp()}
        });
    }

    std::ofstream file(messagesFile);
    if (file.is_open()) {
        file << j.dump(4);
    }
}

void MessageManager::sendMessage(const Message& message) {
    messages.push_back(message);
    saveMessages();
}

std::vector<Message> MessageManager::getReceivedMessages(const std::string& username) {
    std::vector<Message> received;
    for (const auto& m : messages) {
        if (m.getReceiver() == username) {
            received.push_back(m);
        }
    }
    return received;
}

std::vector<Message> MessageManager::getSentMessages(const std::string& username) {
    std::vector<Message> sent;
    for (const auto& m : messages) {
        if (m.getSender() == username) {
            sent.push_back(m);
        }
    }
    return sent;
}

void MessageManager::showUserMessages(const std::string& username) {
    std::cout << "\n📥 Messages received by " << username << ":\n";
    for (const auto& m : getReceivedMessages(username)) {
        std::cout << "From: " << m.getSender() << "\n";
        std::cout << "Message: " << m.getContent() << "\n";
        std::cout << "Date: " << m.getTimestamp() << "\n";
        std::cout << "------------------------\n";
    }
}

std::string MessageManager::getCurrentTimestamp() {
    // Current date and time
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);

    // Format the timestamp as "YYYY-MM-DD HH:MM:SS"
    char timestamp[20];
    std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localTime);
    return std::string(timestamp);
}