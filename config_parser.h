#ifndef CONFIG_PARSER_H
#define CONFIG_PARSER_H

#include <string>
#include <vector>
#include <optional>
#include <yaml-cpp/yaml.h>

struct Pane {
    std::string command;
};

struct Window {
    std::string name;
    std::vector<Pane> panes;
};

struct Config {
    std::string session_name;
    std::optional<std::string> root;
    std::vector<Window> windows;
};

Config parse_config(const std::string& file_path);

#endif // CONFIG_PARSER_H
