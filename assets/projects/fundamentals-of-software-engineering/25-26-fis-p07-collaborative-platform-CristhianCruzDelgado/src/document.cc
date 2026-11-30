#include "document.h"

Document::Document(const std::string& name, const std::string& owner)
    : name(name), owner(owner) {}

std::string Document::getName() const {
    return name;
}

std::string Document::getOwner() const {
    return owner;
}

void Document::setName(const std::string& newName) {
    name = newName;
}

void Document::setOwner(const std::string& newOwner) {
    owner = newOwner;
}