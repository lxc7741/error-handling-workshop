#include "bad_config_loader.hpp"
#include <string>
#include <fstream>

// NOTE FOR STUDENTS: This file is intentionally poor. Your task is to redesign
// the error handling API and implementation of the config loader to make it robust, 
// easy to use and idiomatic.



// Very naive, intentionally poor implementation.
// - Uses a global Config.
// - Returns only bool, no info about the error.
// - Logs to std::cerr inside the loader.
// - Mixes loading, validation, defaults, and logging.
// - Minor nits: takes string, should prefer std::string_view
//      or even std::filesystem::path
std::expected<Config, ConfigError>
load_config(const std::string& path)
{
    std::ifstream in(path);
    if (!in) {
        return std::unexpected(ConfigError::CannotOpen);
    }

    int width = 0;
    int height = 0;
    std::string title;

    // Try to read width and height.
    // We do almost no error checking here on purpose.
    in >> width;
    in >> height;

    if (!in) {
        return std::unexpected(ConfigError::ParseError);
    }

    // Consume the end of line and then read the title line.
    std::getline(in, title);         // consume rest of line after height
    std::getline(in, title);         // actual title line

    if (!in) {
        return std::unexpected(ConfigError::ParseError);
    }

    // Minimal validation (also intentionally weak).
    if (width <= 0 || height <= 0) {
        return std::unexpected(ConfigError::InvalidValue);
    }

    if (title.empty()) {
        return std::unexpected(ConfigError::ParseError);

    }

    return Config{ width, height, title };
}