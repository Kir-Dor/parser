#pragma once

#include <memory>

#include "node.h"

namespace grammar {
  enum class OperationEnum {
    add,
    sub,
    mul,
    div
  };

  class Operation : public Node {
  public:
    Operation(OperationEnum operation, std::unique_ptr<Node>&& left, std::unique_ptr<Node>&& right);
    ~Operation() override;
    [[nodiscard]] std::string to_string() const override;
  private:
    std::unique_ptr<Node> left_;
    std::unique_ptr<Node> right_;
    OperationEnum operation_;
  };
} // namespace grammar

inline grammar::Operation::Operation(OperationEnum operation, std::unique_ptr<Node>&& left, std::unique_ptr<Node>&& right) {
  operation_ = operation;
  left_ = std::move(left);
  right_ = std::move(right);
}

inline grammar::Operation::~Operation() {
  left_.reset();
  right_.reset();
}

inline std::string grammar::Operation::to_string() const {
  std::string operation;
  switch (operation_) {
    case OperationEnum::add : operation = "+"; break;
    case OperationEnum::sub : operation = "-"; break;
    case OperationEnum::mul : operation = "*"; break;
    case OperationEnum::div : operation = "/"; break;
    default :;
  }
  return "(" + left_->to_string() + operation + right_->to_string() + ")";
}