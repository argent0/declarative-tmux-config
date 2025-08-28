# main.py
import argparse
from typing import NoReturn

from config_parser import parse_config
from tmux_manager import create_session

__version__ = "0.1.0"


def main() -> NoReturn:
    """
    Entry point for the declarative-tmux-session tool.
    Parses command-line arguments and orchestrates session creation.
    """
    parser = argparse.ArgumentParser(
        description="A tool to create tmux sessions using a declarative YAML configuration."
    )
    parser.add_argument(
        "config_file",
        type=str,
        help="Path to the YAML configuration file for the tmux session.",
    )
    args = parser.parse_args()

    config = parse_config(args.config_file)
    create_session(config)


if __name__ == "__main__":
    main()