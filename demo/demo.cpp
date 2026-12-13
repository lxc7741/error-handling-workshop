#include <print>
#include <string>
#include "./bad_config_loader.hpp"

int main(){
    std::println("Error Handling Workshop - demo program");

    const std::string path = "data/config_ok.txt";

    const auto result = load_config(path);

    if (!result.has_value()) {
        switch (result.error()) {
        case ConfigError::CannotOpen:
            std::println("Cannot open config file: {}", path);
            break;

        case ConfigError::ParseError:
            std::println("Invalid config file format: {}", path);
            break;

        case ConfigError::InvalidValue:
            std::println("Width and height must be positive: {}", path);
            break;
        }

        return 1;
    }

    std::println("Config:");
    std::println("  width:  {}", result->width);
    std::println("  height:  {}", result->height);
    std::println("  title:  {}", result->title);    

    return 0;
}
