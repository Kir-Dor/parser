#pragma once

#include "node.h"

#include <memory>

namespace grammar {
  class Tree {
  public:
    explicit Tree(std::unique_ptr<Node> root);

    Tree(const Tree& other);
    Tree& operator=(const Tree& other);

    [[nodiscard]] std::string to_string() const;
  private:
    std::shared_ptr<Node> root_;
  };
}

inline grammar::Tree::Tree(std::unique_ptr<Node> root) {
  root_ = std::move(root);
}

inline grammar::Tree::Tree(const Tree &other) {
  root_ = other.root_;
}

inline grammar::Tree &grammar::Tree::operator=(const Tree &other) = default;

inline std::string grammar::Tree::to_string() const {
  return root_->to_string();
}
