#include "project.h"

// Constructor
Project::Project(const std::string& name, const std::string& startDate, 
                 const std::string& endDate, const std::string& description,
                 const std::string& owner, DocumentManager documentManager,
                 bool is_favorite = false) 
    : name(name), startDate(startDate), endDate(endDate), 
      description(description), owner(owner), 
      documentManager(documentManager), is_favorite(is_favorite) {}

// Getters
std::string Project::getName() const {
    return name;
}

std::string Project::getStartDate() const {
    return startDate;
}

std::string Project::getEndDate() const {
    return endDate;
}

std::string Project::getDescription() const {
    return description;
}

std::string Project::getOwner() const {
    return owner;
}

std::string Project::getFavorite() const {
    return is_favorite ? "Yes" : "No";
}

DocumentManager Project::getDocumentManager() const {
    return documentManager;
}

// Setters
void Project::setName(const std::string& newName) {
    name = newName;
}

void Project::setStartDate(const std::string& newStartDate) {
    startDate = newStartDate;
}

void Project::setEndDate(const std::string& newEndDate) {
    endDate = newEndDate;
}

void Project::setDescription(const std::string& newDescription) {
    description = newDescription;
}

void Project::setFavorite(bool favorite) {
    is_favorite = favorite;
}

// Other methods
bool Project::isFavorite() const {
    return is_favorite;
}

void Project::showProjectDetails() const {
    std::cout << "\nProject Details:\n";
    std::cout << "Name: " << name << "\n";
    std::cout << "Start Date: " << startDate << "\n";
    std::cout << "End Date: " << endDate << "\n";
    std::cout << "Favorite: " << is_favorite << "\n";
    std::cout << "Description: " << description << "\n";
    std::cout << "Owner: " << owner << "\n";
}