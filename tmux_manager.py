# tmux_manager.py
import os
from typing import Any, Dict

import libtmux

import sys


def create_session(config: Dict[str, Any]) -> None:
    """
    Creates a tmux session based on the provided configuration.

    :param config: Validated configuration dictionary.
    :raises ValueError: If a session with the same name already exists.
    :raises libtmux.exc.LibTmuxException: If there's an error interacting with tmux.
    """
    server = libtmux.Server()

    session_name = config["session_name"]
    if server.has_session(session_name):
        raise ValueError(f"A tmux session named '{session_name}' already exists.")

    root = config.get("root")
    if root:
        root = os.path.expanduser(root)

    session = server.new_session(
        session_name=session_name, start_directory=root, attach=False
    )

    # sys.exit(0)

    # Remove any initial windows created by default
    # for window in list(session.windows):
    #     window.kill_window()


    for win_config in config["windows"]:
        window = session.new_window(
            window_name=win_config["name"], start_directory=root
        )

        panes = win_config["panes"]
        if not panes:
            continue

        # Set up the first pane
        first_pane = window.attached_pane
        first_pane.send_keys(panes[0]["command"])

        # Create additional panes with vertical splits (left-right)
        for pane_config in panes[1:]:
            new_pane = window.split_window(vertical=False, start_directory=root)
            new_pane.send_keys(pane_config["command"])

        # Apply an even horizontal layout for better usability
        window.select_layout("even-horizontal")
