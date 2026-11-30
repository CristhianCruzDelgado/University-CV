#include "projectManager.h"
#include "project.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include "json.hpp"

using json = nlohmann::json;

ProjectManager::ProjectManager() {
    loadProjects();
}

void ProjectManager::loadProjects() {
    std::ifstream file(projectsFile);
    if (!file.is_open()) {
        // Without a file, start with an empty list
        projects.clear();
        return;
    }

    try {
        json j;
        file >> j;
        projects.clear();

        for (const auto& item : j) {
            DocumentManager documentManager;

            Project project(
                item["name"],
                item["startDate"],
                item["endDate"],
                item["description"],
                item["owner"],
                documentManager,
                item.value("is_favorite", false) // Default value
            );
            projects.push_back(project);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error loading projects: " << e.what() << std::endl;
        projects.clear();
    }
}

void ProjectManager::saveProjects() {
    json j;
    for (const auto& project : projects) {
        json project_json;

        project_json["name"] = project.getName();
        project_json["startDate"] = project.getStartDate();
        project_json["endDate"] = project.getEndDate();
        project_json["description"] = project.getDescription();
        project_json["owner"] = project.getOwner();
        project_json["documents"] = std::to_string(project.getDocumentManager().sz());
        project_json["is_favorite"] = project.isFavorite();

        j.push_back(project_json);
    }

    std::ofstream file(projectsFile);
    if (file.is_open()) {
        file << j.dump(4); // 4-space indentation
    } else {
        std::cerr << "Error saving projects: could not open the file" << std::endl;
    }
}

bool ProjectManager::createProject(const Project& project) {
    // Check whether this user already has a project with the same name
    auto it = std::find_if(projects.begin(), projects.end(), 
        [&project](const Project& p) {
            return p.getName() == project.getName() && p.getOwner() == project.getOwner();
        });

    if (it != projects.end()) {
        return false; // The project already exists
    }

    projects.push_back(project);
    saveProjects();
    return true;
}

bool ProjectManager::updateProject(const Project& project) {
    auto it = std::find_if(projects.begin(), projects.end(), 
        [&project](const Project& p) {
            return p.getName() == project.getName() && p.getOwner() == project.getOwner();
        });

    if (it == projects.end()) {
        return false; // Project not found
    }

    *it = project;
    saveProjects();
    return true;
}

bool ProjectManager::deleteProject(const std::string& owner, const std::string& projectName) {
    auto it = std::remove_if(projects.begin(), projects.end(), 
        [&owner, &projectName](const Project& p) {
            return p.getName() == projectName && p.getOwner() == owner;
        });

    if (it == projects.end()) {
        return false; // The project was not found
    }

    projects.erase(it, projects.end());
    saveProjects();
    return true;
}

void ProjectManager::listUserProjects(const std::string& username) {
    std::cout << "\n=== Projects of " << username << " ===\n";
    bool found = false;

    for (const auto& project : projects) {
        if (project.getOwner() == username) {
            found = true;
            std::cout << "Name: " << project.getName() << "\n";
            std::cout << "Favorite: " << project.getFavorite() << "\n";
            std::cout << "Start date: " << project.getStartDate() << "\n";
            std::cout << "End date: " << project.getEndDate() << "\n";
            std::cout << "Description: " << project.getDescription() << "\n";
            std::cout << "Documents: " << project.getDocumentManager().sz() << "\n";
            std::cout << "------------------------\n";
        }
    }

    if (!found) {
        std::cout << "No projects found for this user.\n";
    }
}

Project ProjectManager::getProject(const std::string& owner, const std::string& projectName) {
    auto it = std::find_if(projects.begin(), projects.end(), 
        [&owner, &projectName](const Project& p) {
            return p.getName() == projectName && p.getOwner() == owner;
        });

    if (it != projects.end()) {
        return *it;
    }

    return Project("", "", "", "", "", DocumentManager(), false);
}

bool ProjectManager::toggleFavorite(const std::string& owner, const std::string& projectName) {
    auto it = std::find_if(projects.begin(), projects.end(), 
        [&owner, &projectName](const Project& p) {
            return p.getName() == projectName && p.getOwner() == owner;
        });

    if (it != projects.end()) {
        it->setFavorite(true);
        saveProjects();
        return true;
    }

    return false; // Project not found
}

std::vector<Project> ProjectManager::getFavoriteProjects(const std::string& owner) const {
    std::vector<Project> favorites;

    for (const auto& p : projects) {
        if (p.getOwner() == owner && p.isFavorite()) {
            favorites.push_back(p);
        }
    }

    return favorites;
}

std::vector<Project> ProjectManager::searchProjectsByName(const std::string& owner, const std::string& name) const {
    std::vector<Project> results;

    for (const auto& p : projects) {
        if (p.getOwner() == owner && p.getName().find(name) != std::string::npos) {
            results.push_back(p);
        }
    }

    return results;
}