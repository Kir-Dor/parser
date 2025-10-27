#pragma once

namespace grammar {
  class Node {
  public:
    virtual std::string to_string() const = 0;
    virtual ~Node() {};
  };
}