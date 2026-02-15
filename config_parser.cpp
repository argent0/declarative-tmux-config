#include "config_parser.h"
#include <yaml-cpp/yaml.h>
#include <stdexcept>
#include <fstream>

Config parse_config(const std::string& file_path) {
    YAML::Node yaml_config;
    try {
        yaml_config = YAML::LoadFile(file_path);
    } catch (const YAML::BadFile&) {
        throw std::runtime_error("Configuration file '" + file_path + "' not found.");
    } catch (const YAML::ParserException& e) {
        throw std::runtime_error("Invalid YAML in '" + file_path + "': " + e.what());
    }

    if (!yaml_config.IsMap()) {
        throw std::runtime_error("Configuration must be a dictionary.");
    }

    auto session_name_node = yaml_config["session_name"];
    if (!session_name_node || !session_name_node.IsScalar()) {
        throw std::runtime_error("Missing required key 'session_name' or it must be a string.");
    }
    std::string session_name = session_name_node.as<std::string>();

    std::optional<std::string> root;
    auto root_node = yaml_config["root"];
    if (root_node) {
        if (!root_node.IsScalar()) {
            throw std::runtime_error("'root' must be a string.");
        }
        root = root_node.as<std::string>();
    }

    auto windows_node = yaml_config["windows"];
    if (!windows_node || !windows_node.IsSequence()) {
        throw std::runtime_error("Missing 'windows' list in configuration or it must be a list.");
    }
    if (windows_node.size() == 0) {
        throw std::runtime_error("'windows' list cannot be empty.");
    }

    std::vector<Window> windows;
    for (const auto& win_node : windows_node) {
        if (!win_node.IsMap()) {
            throw std::runtime_error("Each window must be a dictionary.");
        }
        auto name_node = win_node["name"];
        if (!name_node || !name_node.IsScalar()) {
            throw std::runtime_error("Each window must have a 'name' string.");
        }
        std::string win_name = name_node.as<std::string>();

        auto panes_node = win_node["panes"];
        if (!panes_node || !panes_node.IsSequence()) {
            throw std::runtime_error("Each window must have a 'panes' list.");
        }

        std::vector<Pane> panes;
        for (const auto& pane_node : panes_node) {
            if (!pane_node.IsMap()) {
                throw std::runtime_error("Each pane must be a dictionary.");
            }
            auto cmd_node = pane_node["command"];
            if (!cmd_node || !cmd_node.IsScalar()) {
                throw std::runtime_error("Each pane must have a 'command' string.");
            }
            panes.push_back({cmd_node.as<std::string>()});
        }

        windows.push_back({win_name, panes});
    }

    return {session_name, root, windows};
}
