#ifndef PROJECT_H
#define PROJECT_H

#include <string>
#include <vector>
#include <ctime>
#include <iostream>

#include "documentManager.h"

class Project {
private:
    std::string name;
    std::string startDate;
    std::string endDate;
    std::string description;
    std::string owner;
    DocumentManager documentManager;
    bool is_favorite;
    
public:
    Project(const std::string& name, const std::string& startDate, 
            const std::string& endDate, const std::string& description,
            const std::string& owner,  DocumentManager documentManager, 
            bool is_favorite);
            
    // Getters
    std::string getName() const;
    std::string getStartDate() const;
    std::string getEndDate() const;
    std::string getDescription() const;
    std::string getOwner() const;
    std::string getFavorite() const;

    DocumentManager getDocumentManager() const;
    
    // Setters
    void setName(const std::string& newName);
    void setStartDate(const std::string& newStartDate);
    void setEndDate(const std::string& newEndDate);
    void setDescription(const std::string& newDescription);
    void setFavorite(bool favorite);

    // Other methods
    bool isFavorite() const;
    void showProjectDetails() const;
};

#endif // PROJECT_H