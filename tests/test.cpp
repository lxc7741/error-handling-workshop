#include "pch.h"
#include "../demo/bad_config_loader.hpp"
#include <filesystem>

namespace {
// /FC gives __FILE__ an absolute path, so fixtures work from Test Explorer
// and when tests.exe is launched from a different working directory.
std::filesystem::path fixture_path(const char* name)
{
    return std::filesystem::path{__FILE__}.parent_path().parent_path() / "data" / name;
}
}

DISABLE_WARNINGS_FROM_GTEST

// These tests characterize the starter's bool API. Update them one at a time
// for your chosen API. Each failing input should report a specific ConfigError.

TEST(ConfigLoader, LoadsKnownGoodFile)
{
    const auto path = fixture_path("config_ok.txt");
    const auto result = load_config(path.string());
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->width, 1280);
    EXPECT_EQ(result->height, 720);
    EXPECT_EQ(result->title, "My Awesome Game");
}

TEST(ConfigLoader, HandlesMissingFile)
{
    const auto path = fixture_path("does_not_exist.txt");
    ASSERT_TRUE(std::filesystem::is_directory(path.parent_path())) << path.parent_path();
    ASSERT_FALSE(std::filesystem::exists(path)) << path;
    const auto result = load_config(path.string());
    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), ConfigError::CannotOpen);
}

TEST(ConfigLoader, HandlesMalformedFile)
{
    const auto path = fixture_path("config_malformed.txt");
    ASSERT_TRUE(std::filesystem::is_regular_file(path)) << path;
    const auto result = load_config(path.string());
    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), ConfigError::ParseError);
}

TEST(ConfigLoader, RejectsTruncatedConfig)
{
    const auto path = fixture_path("config_missing_field.txt");
    ASSERT_TRUE(std::filesystem::is_regular_file(path)) << path;
    const auto result = load_config(path.string());
    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), ConfigError::ParseError);
}

TEST(ConfigLoader, HandlesInvalidValues)
{
    const auto path = fixture_path("config_invalid_value.txt");
    ASSERT_TRUE(std::filesystem::is_regular_file(path)) << path;
    const auto result = load_config(path.string()); 
    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), ConfigError::InvalidValue);
}

TEST(ConfigLoader, RejectsEmptyTitle)
{
    const auto path = fixture_path("config_empty_title.txt");

    ASSERT_TRUE(std::filesystem::is_regular_file(path)) << path;

    const auto result = load_config(path.string());

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(result.error(), ConfigError::ParseError);
}

TEST(ConfigLoader, RejectsTrailingCharacters)
{
    const auto path = fixture_path("config_trailing_characters.txt");

    ASSERT_TRUE(std::filesystem::is_regular_file(path)) << path;

    const auto result = load_config(path.string());

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(result.error(), ConfigError::ParseError);
}
RESTORE_WARNINGS
