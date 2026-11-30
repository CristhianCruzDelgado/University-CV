#ifndef USER_H
#define USER_H

#include <string>
#include <vector>


class User {
 public:
  User(const std::string& username, const std::string& password_hash, 
        bool is_active = true, const std::string& recovery_token = "");
  
  // Getters
  std::string getUsername() const;
  std::string getPasswordHash() const;
  std::string getRecoveryToken() const;
  bool isActive() const;
  
  // Setters
  void setPasswordHash(const std::string& new_hash);
  void setRecoveryToken(const std::string& token);
  void setActive(bool active);
  
  // Static methods
  static std::string hashPassword(const std::string& password);
  static std::string generateRecoveryToken();
  // Notification preferences  
  struct NotificationPrefs {
      bool email_notifications = true;
      bool app_notifications = true;
      bool project_updates = true;
      bool message_notifications = true;
};

  struct Reminder {
      std::string date;
      std::string time;
      std::string message;
      std::string project_name; // Optional: the related project
};

  NotificationPrefs getNotificationPrefs() const;
  void setNotificationPrefs(const NotificationPrefs& prefs);
  NotificationPrefs notification_prefs_;
  std::vector<Reminder> reminders_;

// Reminders
  void addReminder(const Reminder& reminder);
  bool removeReminder(size_t index);
  const std::vector<Reminder>& getReminders() const;
  
 private:
   std::string username_;
   std::string password_hash_;
   std::string recovery_token_;
   bool is_active_; 
};

#endif