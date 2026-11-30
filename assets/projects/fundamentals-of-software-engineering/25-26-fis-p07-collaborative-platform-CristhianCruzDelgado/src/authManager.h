#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include "user.h"
#include <vector>
#include <fstream>
#include <sstream>

class AuthManager {
 public:
  AuthManager();
  
  // Main features
  bool registerUser(const std::string& username, const std::string& password);
  bool loginUser(const std::string& username, const std::string& password);
  bool requestPasswordReset(const std::string& username);
  bool resetPassword(const std::string& username, 
                    const std::string& token,
                    const std::string& new_password);
  bool changePassword(const std::string& username,
                    const std::string& old_password,
                    const std::string& new_password);
  
  // Helper methods
  bool userExists(const std::string& username) const;
  void printRecoveryToken(const std::string& username); // For demonstration
  
  void showReminders(const std::string& username) const;
  bool addReminder(const std::string& username, 
  const std::string& date, const std::string& time,
  const std::string& message, const std::string& project_name = "");
  bool removeReminder(const std::string& username, size_t index);
  void showNotificationPrefs(const std::string& username) const;
  bool updateNotificationPrefs(const std::string& username, 
  bool email, bool app, 
  bool project_updates, bool messages);
  User* findUserByUsername(const std::string& username);

 private:
  std::vector<User> users_;
  std::string database_file_ = "../data/users.db";
  
  void loadUsers();
  void saveUsers();
  const User* findUserByUsername(const std::string& username) const; // Const version
};

#endif