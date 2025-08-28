# config_parser.py
from typing import Any, Dict
import yaml


def parse_config(file_path: str) -> Dict[str, Any]:
    """
    Loads and validates the YAML configuration file for the tmux session.

    :param file_path: Path to the YAML file.
    :return: Parsed and validated configuration dictionary.
    :raises ValueError: If the configuration is invalid or missing required fields.
    :raises FileNotFoundError: If the file does not exist.
    """
    try:
        with open(file_path, "r") as file:
            config = yaml.safe_load(file)
    except FileNotFoundError:
        raise FileNotFoundError(f"Configuration file '{file_path}' not found.")
    except yaml.YAMLError as e:
        raise ValueError(f"Invalid YAML in '{file_path}': {e}")

    # Validate required fields
    if not isinstance(config, dict):
        raise ValueError("Configuration must be a dictionary.")

    required_keys = ["session_name"]
    for key in required_keys:
        if key not in config:
            raise ValueError(f"Missing required key '{key}' in configuration.")

    if not isinstance(config["session_name"], str):
        raise ValueError("'session_name' must be a string.")

    # Validate optional 'root'
    if "root" in config and not isinstance(config["root"], str):
        raise ValueError("'root' must be a string.")

    # Validate 'windows'
    if "windows" not in config:
        raise ValueError("Missing 'windows' list in configuration.")
    if not isinstance(config["windows"], list):
        raise ValueError("'windows' must be a list.")
    if not config["windows"]:
        raise ValueError("'windows' list cannot be empty.")

    for window in config["windows"]:
        if not isinstance(window, dict):
            raise ValueError("Each window must be a dictionary.")
        if "name" not in window or not isinstance(window["name"], str):
            raise ValueError("Each window must have a 'name' string.")
        if "panes" not in window or not isinstance(window["panes"], list):
            raise ValueError("Each window must have a 'panes' list.")
        for pane in window["panes"]:
            if not isinstance(pane, dict):
                raise ValueError("Each pane must be a dictionary.")
            if "command" not in pane or not isinstance(pane["command"], str):
                raise ValueError("Each pane must have a 'command' string.")

    return config
