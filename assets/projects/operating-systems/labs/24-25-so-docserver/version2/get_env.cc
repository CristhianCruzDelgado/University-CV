#include "get_env.h"

std::string GetEnv(const std::string& name) {
  char* variable = std::getenv(name.c_str());
  if (variable) {
    return std::string(variable);
  } else {
    return std::string();
  }
}