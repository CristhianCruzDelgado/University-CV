#include "authManager.h"

#include <algorithm>
#include <iostream>

AuthManager::AuthManager() {
    loadUsers();
}

void AuthManager::loadUsers() {
    std::ifstream file(database_file_);
    if(!file.is_open()) return;
    
    std::string line;
    while(std::getline(file, line)) {
        std::istringstream iss(line);
        std::string username, password_hash, token;
        bool is_active;
        
        if(std::getline(iss, username, ';') && 
           std::getline(iss, password_hash, ';') && 
           (iss >> is_active) && 
           std::getline(iss >> std::ws, token)) {
            users_.emplace_back(username, password_hash, is_active, token);
        }
    }
    file.close();
}

void AuthManager::saveUsers() {
    std::ofstream file(database_file_);
    for(const auto& user : users_) {
        file << user.getUsername() << ";"
             << user.getPasswordHash() << ";"
             << user.isActive() << ";"
             << user.getRecoveryToken() << "\n";
    }
    file.close();
}

User* AuthManager::findUserByUsername(const std::string& username) {
  auto it = std::find_if(users_.begin(), users_.end(), 
      [&username](const User& u) { return u.getUsername() == username; });
  return it != users_.end() ? &(*it) : nullptr;
}

const User* AuthManager::findUserByUsername(const std::string& username) const {
  auto it = std::find_if(users_.begin(), users_.end(), 
      [&username](const User& u) { return u.getUsername() == username; });
  return it != users_.end() ? &(*it) : nullptr;
}

bool AuthManager::registerUser(const std::string& username, const std::string& password) {
  if(userExists(username)) {
    std::cout << "Error: the user already exists.\n";
    return false;
  }
  
  std::string hashed_password = User::hashPassword(password);
  users_.emplace_back(username, hashed_password);
  saveUsers();
  
  std::cout << "User registered successfully.\n";
  return true;
}

bool AuthManager::loginUser(const std::string& username, const std::string& password) {
  User* user = findUserByUsername(username);
  if(!user || !user->isActive()) {
    std::cout << "Error: user not found or account inactive.\n";
    return false;
  }
  
  std::string hashed_password = User::hashPassword(password);
  if(user->getPasswordHash() != hashed_password) {
    std::cout << "Error: wrong password.\n";
    return false;
  }
  
  std::cout << "Welcome, " << username << "!\n";
  return true;
}

bool AuthManager::requestPasswordReset(const std::string& username) {
  User* user = findUserByUsername(username);
  if(!user) {
    std::cout << "Error: user not found.\n";
    return false;
  }
  
  std::string token = User::generateRecoveryToken();
  user->setRecoveryToken(token);
  saveUsers();
  
  // A real application would email the token here
  std::cout << "Recovery token generated for " << username << "\n";
  return true;
}

bool AuthManager::resetPassword(const std::string& username, const std::string& token, const std::string& new_password) {
  User* user = findUserByUsername(username);
  if(!user || user->getRecoveryToken() != token) {
    std::cout << "Error: invalid token or user not found.\n";
    return false;
  }
  
  std::string hashed_password = User::hashPassword(new_password);
  user->setPasswordHash(hashed_password);
  user->setRecoveryToken(""); // Invalidate the token after use
  saveUsers();
  
  std::cout << "Password reset successfully.\n";
  return true;
}

bool AuthManager::changePassword(const std::string& username, const std::string& old_password, const std::string& new_password) {
  User* user = findUserByUsername(username);
  if(!user) {
      std::cout << "Error: user not found.\n";
      return false;
  }
  
  std::string hashed_old_password = User::hashPassword(old_password);
  if(user->getPasswordHash() != hashed_old_password) {
      std::cout << "Error: wrong current password.\n";
      return false;
  }
  
  std::string hashed_new_password = User::hashPassword(new_password);
  user->setPasswordHash(hashed_new_password);
  saveUsers();
  
  std::cout << "Password changed successfully.\n";
  return true;
}

bool AuthManager::userExists(const std::string& username) const {
  return findUserByUsername(username) != nullptr;
}

void AuthManager::printRecoveryToken(const std::string& username) {
  User* user = findUserByUsername(username);
  if(user) {
    std::cout << "Recovery token for " << username 
              << ": " << user->getRecoveryToken() << "\n";
  } else {
    std::cout << "User not found.\n";
  }
}

bool AuthManager::updateNotificationPrefs(const std::string& username, 
  bool email, bool app, 
  bool project_updates, bool messages) {
User* user = findUserByUsername(username);
if (!user) return false;

User::NotificationPrefs prefs;
prefs.email_notifications = email;
prefs.app_notifications = app;
prefs.project_updates = project_updates;
prefs.message_notifications = messages;

user->setNotificationPrefs(prefs);
saveUsers();
return true;
}

bool AuthManager::addReminder(const std::string& username, 
const std::string& date, const std::string& time,
const std::string& message, const std::string& project_name) {
User* user = findUserByUsername(username);
if (!user) return false;

User::Reminder reminder;
reminder.date = date;
reminder.time = time;
reminder.message = message;
reminder.project_name = project_name;

user->addReminder(reminder);
saveUsers();
return true;
}

bool AuthManager::removeReminder(const std::string& username, size_t index) {
User* user = findUserByUsername(username);
if (!user) return false;

bool result = user->removeReminder(index);
if (result) saveUsers();
return result;
}

void AuthManager::showReminders(const std::string& username) const {
const User* user = findUserByUsername(username);
if (!user) {
std::cout << "User not found.\n";
return;
}

const auto& reminders = user->getReminders();
if (reminders.empty()) {
std::cout << "No reminders scheduled.\n";
return;
}

std::cout << "\n=== Reminders ===\n";
for (size_t i = 0; i < reminders.size(); ++i) {
const auto& r = reminders[i];
std::cout << i+1 << ". " << r.date << " at " << r.time << "\n";
std::cout << "   Message: " << r.message << "\n";
if (!r.project_name.empty()) {
std::cout << "   Project: " << r.project_name << "\n";
}
std::cout << "------------------------\n";
}
}

void AuthManager::showNotificationPrefs(const std::string& username) const {
const User* user = findUserByUsername(username);
if (!user) {
std::cout << "User not found.\n";
return;
}

auto prefs = user->getNotificationPrefs();
std::cout << "\n=== Notification Preferences ===\n";
std::cout << "1. Email notifications: " << (prefs.email_notifications ? "On" : "Off") << "\n";
std::cout << "2. In-app notifications: " << (prefs.app_notifications ? "On" : "Off") << "\n";
std::cout << "3. Project updates: " << (prefs.project_updates ? "On" : "Off") << "\n";
std::cout << "4. Message notifications: " << (prefs.message_notifications ? "On" : "Off") << "\n";
}