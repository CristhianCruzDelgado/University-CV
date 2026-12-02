#ifndef PROJECT_MANAGER_H
#define PROJECT_MANAGER_H

#include <string>
#include <vector>

#include "project.h"

class ProjectManager {
 private:
  std::string projectsFile = "../data/projects.json";

  void loadProjects();
  void saveProjects();

  std::vector<Project> projects;

 public:
  ProjectManager();

  bool createProject(const Project& project);
  bool updateProject(const Project& project);
  bool deleteProject(const std::string& owner, const std::string& projectName);
  void listUserProjects(const std::string& username);
  Project getProject(const std::string& owner, const std::string& projectName);
  bool toggleFavorite(const std::string& owner, const std::string& projectName);
  std::vector<Project> getFavoriteProjects(const std::string& owner) const;
  std::vector<Project> searchProjectsByName(const std::string& owner,
                                            const std::string& name) const;

};

#endif  // PROJECT_MANAGER_H