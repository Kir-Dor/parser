#pragma once

#include "node.h"

#include <cstdint>
#include <ostream>

namespace grammar {
  class Value : public Node {
  public:
    explicit Value(uint32_t value) : value_(value) {};
    [[nodiscard]] std::string to_string() const override;
  private:
    uint64_t value_;
  };
} // namespace grammar

inline std::string grammar::Value::to_string() const {
  return std::to_string(value_);
}