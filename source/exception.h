#pragma once

#include <exception>
#include <string>

namespace except {
  class BaseException : public std::exception {
  public:
    BaseException() = default;
    BaseException(const std::string& message) : message_(message) {}

    const char* what() const noexcept final {
      return message_.c_str();
    }
  protected:
    std::string message_;
  };
}