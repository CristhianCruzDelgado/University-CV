#include "safe_map.h"

SafeMap::SafeMap(void* mem, size_t size) noexcept : mem_(mem), size_(size) {
  if (mem != MAP_FAILED && size > 0) {
    sv_ = std::string_view(static_cast<char*>(mem), size);
  } else {
    sv_ = "";
  }
}

SafeMap::SafeMap() noexcept : sv_(""), mem_(MAP_FAILED), size_(0) {}

SafeMap::SafeMap(SafeMap&& other) noexcept
    : sv_(other.sv_), mem_(other.mem_), size_(other.size_) {
  other.sv_ = "";
  other.mem_ = MAP_FAILED;
  other.size_ = 0;
}

SafeMap& SafeMap::operator=(SafeMap&& other) noexcept {
  if (this != &other && mem_ != other.mem_) {
    munmap(mem_, size_);
    sv_ = other.sv_;
    mem_ = other.mem_;
    size_ = other.size_;
    other.sv_ = "";
    other.mem_ = MAP_FAILED;
    other.size_ = 0;
  }
  return *this;
}

SafeMap::~SafeMap() noexcept {
  if (mem_ != MAP_FAILED) {
    munmap(mem_, size_);
  }
}

bool SafeMap::is_valid() const noexcept {
  return mem_ != MAP_FAILED && size_ > 0;
}

std::string_view SafeMap::get_sv() const noexcept { return sv_; }

size_t SafeMap::get_size() const noexcept { return size_; }
