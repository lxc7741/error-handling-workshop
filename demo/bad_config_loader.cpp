#include "bad_config_loader.hpp"
#include <string>
#include <fstream>
#include <sstream>
std::expected<Config, ConfigError>
load_config(const std::string& path)
{
    std::ifstream in(path);
    if (!in) {
        return std::unexpected(ConfigError::CannotOpen);
    }

    std::string widthLine;
    std::string heightLine;
    std::string title;

    if (!std::getline(in, widthLine) ||
        !std::getline(in, heightLine) ||
        !std::getline(in, title)) {
        return std::unexpected(ConfigError::ParseError);
    }

    int width = 0;
    int height = 0;

    std::istringstream widthInput(widthLine);
    std::istringstream heightInput(heightLine);

    if (!(widthInput >> width) ||
        !(heightInput >> height)) {
        return std::unexpected(ConfigError::ParseError);
    }

    widthInput >> std::ws;
    heightInput >> std::ws;

    if (!widthInput.eof() || !heightInput.eof()) {
        return std::unexpected(ConfigError::ParseError);
    }

    if (width <= 0 || height <= 0) {
        return std::unexpected(ConfigError::InvalidValue);
    }

    if (title.empty()) {
        return std::unexpected(ConfigError::ParseError);

    }

    return Config{ width, height, title };
}