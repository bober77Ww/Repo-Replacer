#include <gtest/gtest.h>
#include <string>
#include <stdexcept>
#include <map>
#include "replacer.h"

TEST(ReplaceRepositoriesTest, WithQuotes) {
    std::string cmake_text = "FetchContent_Declare(demo GIT_REPOSITORY \"old.git\")";
    std::map<std::string, std::string> rules;
    rules["old.git"] = "new.git";
    std::string result = replace_repositories(cmake_text, rules);

    EXPECT_EQ(result, "FetchContent_Declare(demo GIT_REPOSITORY \"new.git\")");
}
TEST(ReplaceRepositoriesTest, WithoutQuotes) {
    std::string cmake_text = "FetchContent_Declare(demo GIT_REPOSITORY old.git)";
    std::map<std::string, std::string> rules;
    rules["old.git"] = "new.git";
    std::string result = replace_repositories(cmake_text, rules);

    EXPECT_EQ(result, "FetchContent_Declare(demo GIT_REPOSITORY new.git)");
}
TEST(ReplaceRepositoriesTest, MultiBlocks) {
    std::string cmake_text = "FetchContent_Declare(demo1 GIT_REPOSITORY old1.git)\nFetchContent_Declare(demo2 GIT_REPOSITORY old2.git)";
    std::map<std::string, std::string> rules;
    rules["old1.git"] = "new1.git";
    rules["old2.git"] = "new2.git";
    std::string result = replace_repositories(cmake_text, rules);

    EXPECT_EQ(result, "FetchContent_Declare(demo1 GIT_REPOSITORY new1.git)\nFetchContent_Declare(demo2 GIT_REPOSITORY new2.git)");
}
TEST(ReplaceRepositoriesTest, MissingRule) {
    std::string cmake_text = "FetchContent_Declare(demo1 GIT_REPOSITORY old1.git)\nFetchContent_Declare(demo2 GIT_REPOSITORY old2.git)";
    std::map<std::string, std::string> rules;
    rules["old1.git"] = "new1.git";

    EXPECT_THROW(replace_repositories(cmake_text, rules), std::runtime_error);
}
TEST(ReplaceRepositoriesTest, NoBlocks) {
    std::string cmake_text = "cmake_minimum_required(VERSION 3.16)\nproject(demo)\nadd_executable(demo main.cpp)";
    std::map<std::string, std::string> rules;
    rules["old.git"] = "new.git";
    std::string result = replace_repositories(cmake_text, rules);

    EXPECT_EQ(result, cmake_text);
}
TEST(ReplaceRepositoriesTest, LongerUrl) {
    std::string cmake_text = "FetchContent_Declare(demo1 GIT_REPOSITORY old1.git)\nFetchContent_Declare(demo2 GIT_REPOSITORY old2.git)";
    std::map<std::string, std::string> rules;
    rules["old1.git"] = "new11111.git";
    rules["old2.git"] = "new2.git";
    std::string result = replace_repositories(cmake_text, rules);

    EXPECT_EQ(result, "FetchContent_Declare(demo1 GIT_REPOSITORY new11111.git)\nFetchContent_Declare(demo2 GIT_REPOSITORY new2.git)");
}
TEST(ReplaceRepositoriesTest, ShorterUrl) {
    std::string cmake_text = "FetchContent_Declare(demo1 GIT_REPOSITORY old11111.git)\nFetchContent_Declare(demo2 GIT_REPOSITORY old2.git)";
    std::map<std::string, std::string> rules;
    rules["old11111.git"] = "new1.git";
    rules["old2.git"] = "new2.git";
    std::string result = replace_repositories(cmake_text, rules);

    EXPECT_EQ(result, "FetchContent_Declare(demo1 GIT_REPOSITORY new1.git)\nFetchContent_Declare(demo2 GIT_REPOSITORY new2.git)");
}
TEST(ReplaceRepositoriesTest, EmptyUrl) {
    std::string cmake_text = "FetchContent_Declare(demo GIT_REPOSITORY \"\")";
    std::map<std::string, std::string> rules;
    rules[""] = "new.git";

    EXPECT_THROW(replace_repositories(cmake_text, rules), std::runtime_error);
}
TEST(ReplaceRepositoriesTest, PreserveGitTag) {
    std::string cmake_text = "FetchContent_Declare(demo GIT_REPOSITORY \"old.git\" GIT_TAG 123)";
    std::map<std::string, std::string> rules;
    rules["old.git"] = "new.git";
    std::string result = replace_repositories(cmake_text, rules);

    EXPECT_EQ(result, "FetchContent_Declare(demo GIT_REPOSITORY \"new.git\" GIT_TAG 123)");
}