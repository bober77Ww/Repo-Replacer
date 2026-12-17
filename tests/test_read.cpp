#include <gtest/gtest.h>
#include <string>
#include <fstream>
#include <stdexcept>
#include <filesystem>
#include "read.h"

TEST(ParseRulesTest, OneRule) {
    std::string text = "a b";
    auto rules = parse_rules(text);

    EXPECT_EQ(rules.size(), 1u);
    EXPECT_EQ(rules.at("a"), "b");
}
TEST(ParseRulesTest, MultipleRules) {
    std::string text = "a b\nc d\ne f";
    auto rules = parse_rules(text);

    EXPECT_EQ(rules.size(), 3u);
    EXPECT_EQ(rules.at("a"), "b");
    EXPECT_EQ(rules.at("c"), "d");
    EXPECT_EQ(rules.at("e"), "f");
}
TEST(ParseRulesTest, NoTrailingNewline) {
    std::string text = "a b\nc d";
    auto rules = parse_rules(text);

    EXPECT_EQ(rules.size(), 2u);
    EXPECT_EQ(rules.at("c"), "d");
}
TEST(ParseRulesTest, MissingNewUrl) {
    std::string text = "a b\nc";

    EXPECT_THROW(parse_rules(text), std::runtime_error);
}
TEST(ParseRulesTest, EmptyText) {
    std::string text = "";
    auto rules = parse_rules(text);

    EXPECT_TRUE(rules.empty());   
}


TEST(ReadFileTest, ExistingFile) {
    std::string path = "test_existing.txt";
    std::ofstream output (path);

    ASSERT_TRUE(output.is_open());

    output << "Hello world";
    output.close();

    std::string text = read_file(path);

    EXPECT_EQ(text, "Hello world");

    std::filesystem::remove(path);
}
TEST(ReadFileTest, EmptyFile) {
    std::string path = "test_empty.txt";
    std::ofstream output (path);

    ASSERT_TRUE(output.is_open());

    output.close();

    std::string text = read_file(path);

    EXPECT_TRUE(text.empty());

    std::filesystem::remove(path);
}
TEST(ReadFileTest, NonExistingFile) {
    std::string path = "test_non_exist.txt";

    EXPECT_THROW(read_file(path), std::runtime_error);
}
TEST(ReadFileTest, MultiLineFile) {
    std::string path = "test_multi.txt";
    std::ofstream output (path);

    ASSERT_TRUE(output.is_open());

    output << "Hello\nworld\ntest";
    output.close();

    std::string text = read_file(path);

    EXPECT_EQ(text, "Hello\nworld\ntest");

    std::filesystem::remove(path);
}