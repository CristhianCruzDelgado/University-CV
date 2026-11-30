#include "documentManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include "json.hpp"

using json = nlohmann::json;

DocumentManager::DocumentManager() {
    loadDocuments();
}

void DocumentManager::loadDocuments() {
    std::ifstream file(documentsFile);
    if (!file.is_open()) {
        // Without a file, start with an empty list
        documents.clear();
        return;
    }

    try {
        json j;
        file >> j;
        documents.clear();

        for (const auto& item : j) {
            Document document(
                item["name"],
                item["owner"]
            );
            documents.push_back(document);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error loading documents: " << e.what() << std::endl;
        documents.clear();
    }
}

void DocumentManager::saveDocuments() {
    json j;
    for (const auto& document : documents) {
        j.push_back({
            {"name", document.getName()},
            {"owner", document.getOwner()},
        });
    }

    std::ofstream file(documentsFile);
    if (file.is_open()) {
        file << j.dump(4); // 4-space indentation
    } else {
        std::cerr << "Error saving documents: could not open the file" << std::endl;
    }
}

bool DocumentManager::createDocument(const Document& document) {
    // Check whether this user already has a document with the same name
    auto it = std::find_if(documents.begin(), documents.end(), 
        [&document](const Document& d) {
            return d.getName() == document.getName() && d.getOwner() == document.getOwner();
        });

    if (it != documents.end()) {
        return false; // The document already exists
    }

    documents.push_back(document);
    saveDocuments();
    return true;
}

bool DocumentManager::updateDocument(const Document& doc) {
    return false;
}

bool DocumentManager::deleteDocument(const std::string& owner, const std::string& documentName) {
    // Check whether this user already has a document with the same name
    auto it = std::remove_if(documents.begin(), documents.end(), 
        [&owner, &documentName](const Document& d) {
            return d.getName() == documentName && d.getOwner() == owner;
        });

    if (it != documents.end()) {
        return false; // The document was not found
    }

    documents.erase(it, documents.end());
    saveDocuments();
    return true;
}

void DocumentManager::listUserDocuments(const std::string& username) {
    std::cout << "\n=== Documents of " << username << " ===\n";
    bool found = false;

    for (const auto& document : documents) {
        if (document.getOwner() == username) {
            found = true;
            std::cout << "Name: " << document.getName() << "\n";
            std::cout << "------------------------\n";
        }
    }

    if (!found) {
        std::cout << "No documents found for this user.\n";
    }
}

Document DocumentManager::getDocument(const std::string& owner, const std::string& documentName) const {
    // Check whether this user already has a document with the same name
    auto it = std::find_if(documents.begin(), documents.end(), 
        [&owner, &documentName](const Document& d) {
            return d.getName() == documentName && d.getOwner() == owner;
        });

    if (it != documents.end()) {
        return *it;
    }

    return Document("", "");
}

int DocumentManager::sz() const {
    return documents.size();
}