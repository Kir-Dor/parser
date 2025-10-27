#pragma once

#include "tree.h"
#include "operation.h"
#include "value.h"
#include "exception.h"

#include <string>
#include <vector>

namespace grammar {
  class LexicalException final : public except::BaseException {using BaseException::BaseException;};
  class SyntaxException final : public except::BaseException {using BaseException::BaseException;};

  class Parser {
  public:
    Parser(const std::string& input);
    Tree Parse();
    static Tree Parse(const std::string& input);
  private:
    std::vector<std::string> tokens_{};
    std::size_t token_position_ = 0;

    void ParseTokens(const std::string &input);

    template <typename... Args>
    bool IsMatch(Args... tokens_for_match) const;

    template <typename... Args>
    std::string& Match(Args... tokens_for_match);

    std::unique_ptr<Node> S();
    std::unique_ptr<Node> M();
    std::unique_ptr<Node> P();
  };
} // namespace grammar

inline grammar::Parser::Parser(const std::string &input) {
  ParseTokens(input);
}

inline grammar::Tree grammar::Parser::Parse() {
  Tree tree(S());
  if (token_position_ < tokens_.size()) {
    throw SyntaxException("Syntax Error");
  }
  return tree;
}

inline grammar::Tree grammar::Parser::Parse(const std::string &input) {
  Parser parser(input);
  return parser.Parse();
}

inline void grammar::Parser::ParseTokens(const std::string &input) {
  for (std::size_t i = 0; i < input.size(); i++) {
    if (input[i] >= '0' && input[i] <= '9') {
      std::size_t start = i;
      while (input[i] >= '0' && input[i] <= '9') {
        i++;
      }
      tokens_.push_back(input.substr(start, i - start));
    }
    switch (input[i]) {
      case '+': tokens_.emplace_back("+"); break;
      case '-': tokens_.emplace_back("-"); break;
      case '*': tokens_.emplace_back("*"); break;
      case '/': tokens_.emplace_back("/"); break;
      case '(': tokens_.emplace_back("("); break;
      case ')': tokens_.emplace_back(")"); break;
      case ' ': break;
      case '\n': break;
      case '\r': break;
      case '\0': break;
      case '\t': break;
      default: throw LexicalException("invalid input symbols");
    }
  }
}

template <typename... Args>
bool grammar::Parser::IsMatch(Args... tokens_for_match) const {
  std::string matching_string = ((std::string(tokens_for_match) + " ") + ...);
  std::size_t token_position = token_position_;
  if (token_position >= tokens_.size()) {
    return false;
  }
  if (matching_string.find(tokens_[token_position]) != std::string::npos) {
    return true;
  }
  return false;
}

template <typename... Args>
std::string& grammar::Parser::Match(Args... tokens_for_match) {
  std::string matching_string = ((std::string(tokens_for_match) + " ") + ...);
  if (matching_string.find(tokens_[token_position_]) != std::string::npos) {
    std::string& result = tokens_[token_position_];
    token_position_++;
    return result;
  }
  throw SyntaxException("matching tokens not found!");
}

inline std::unique_ptr<grammar::Node> grammar::Parser::S() {
  std::unique_ptr<Node> result = M();
  while (IsMatch("+", "-")) {
    std::string& op = Match("+", "-");
    std::unique_ptr<Node> temp = M();
    OperationEnum op_type;
    if (op == "+") {
      op_type = OperationEnum::add;
    }
    if (op == "-") {
      op_type = OperationEnum::sub;
    }
    result = std::make_unique<Operation>(op_type, std::move(result), std::move(temp));
  }
  return result;
}

inline std::unique_ptr<grammar::Node> grammar::Parser::M() {
  std::unique_ptr<Node> result = P();
  while (IsMatch("*", "/")) {
    std::string& op = Match("*", "/");
    std::unique_ptr<Node> temp = P();
    OperationEnum op_type;
    if (op == "*") {
      op_type = OperationEnum::mul;
    }
    if (op == "/") {
      op_type = OperationEnum::div;
    }
    result = std::make_unique<Operation>(op_type, std::move(result), std::move(temp));
  }
  return result;
}

inline std::unique_ptr<grammar::Node> grammar::Parser::P() {
  if (IsMatch("(")) {
    Match("(");
    std::unique_ptr<Node> result = S();
    Match(")");
    return result;
  }

  try {
    std::unique_ptr<Node> result = std::make_unique<Value>(std::stoul(tokens_[token_position_]));
    token_position_++;
    return result;
  }
  catch (const std::invalid_argument& e) {
    throw SyntaxException("invalid input");
  }
}