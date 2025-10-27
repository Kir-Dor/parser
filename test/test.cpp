#include <gtest/gtest.h>

#include <parser.h>

TEST(Parser_exceptions, lexical) {
  EXPECT_THROW(grammar::Parser::Parse("2+2.2"), grammar::LexicalException);
  EXPECT_THROW(grammar::Parser::Parse("2+{2}"), grammar::LexicalException);
}

TEST(Parser_exceptions, syntax) {
  EXPECT_THROW(grammar::Parser::Parse("2++22"), grammar::SyntaxException);
  EXPECT_THROW(grammar::Parser::Parse("2+2 2"), grammar::SyntaxException);
  EXPECT_THROW(grammar::Parser::Parse("(2+2+)2"), grammar::SyntaxException);
}

TEST(Parser_main, 1) {
  grammar::Parser parser("2+2*2");
  grammar::Tree tree = parser.Parse();
  EXPECT_EQ(tree.to_string(), "(2+(2*2))");
}

TEST(Parser_main, 2) {
  grammar::Parser parser("(2+2)*2");
  grammar::Tree tree = parser.Parse();
  EXPECT_EQ(tree.to_string(), "((2+2)*2)");
}

TEST(Parser_main, 3) {
  grammar::Parser parser("2+2+2");
  grammar::Tree tree = parser.Parse();
  EXPECT_EQ(tree.to_string(), "((2+2)+2)");
}