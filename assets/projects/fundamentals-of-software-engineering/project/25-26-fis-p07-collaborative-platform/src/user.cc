#include "user.h"

#include <openssl/sha.h>
#include <iomanip>
#include <sstream>
#include <random>

User::User(const std::string& username, const std::string& password_hash, 
           bool is_active, const std::string& recovery_token)
    : username_(username), password_hash_(password_hash),
      is_active_(is_active), recovery_token_(recovery_token) {}

// Getters
std::string User::getUsername() const { return username_; }
std::string User::getPasswordHash() const { return password_hash_; }
std::string User::getRecoveryToken() const { return recovery_token_; }
bool User::isActive() const { return is_active_; }

// Setters
void User::setPasswordHash(const std::string& new_hash) { password_hash_ = new_hash; }
void User::setRecoveryToken(const std::string& token) { recovery_token_ = token; }
void User::setActive(bool active) { is_active_ = active; }

// Password hash (SHA-256)
std::string User::hashPassword(const std::string& password) {
  unsigned char hash[SHA256_DIGEST_LENGTH];
  SHA256_CTX sha256;
  SHA256_Init(&sha256);
  SHA256_Update(&sha256, password.c_str(), password.size());
  SHA256_Final(hash, &sha256);
  
  std::stringstream ss;
  for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
      ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
  }
  
  return ss.str();
}

// Random token generator
std::string User::generateRecoveryToken() {
  const std::string chars = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
  std::random_device rd;
  std::mt19937 generator(rd());
  std::uniform_int_distribution<> dist(0, chars.size() - 1);
  
  std::string token;
  for(int i = 0; i < 32; ++i) {
      token += chars[dist(generator)];
  }
  
  return token;
}

User::NotificationPrefs User::getNotificationPrefs() const {
  return notification_prefs_;
}

void User::setNotificationPrefs(const NotificationPrefs& prefs) {
  notification_prefs_ = prefs;
}

void User::addReminder(const Reminder& reminder) {
  reminders_.push_back(reminder);
}

bool User::removeReminder(size_t index) {
  if (index >= reminders_.size()) {
      return false;
  }
  reminders_.erase(reminders_.begin() + index);
  return true;
}

const std::vector<User::Reminder>& User::getReminders() const {
  return reminders_;
}