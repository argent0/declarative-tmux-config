# tmux_manager.py
import os
from typing import Any, Dict, List

import libtmux


def _setup_panes(window: libtmux.Window, panes: List[Dict[str, str]], root: str | None) -> None:
    """
    Sets up panes in a given window based on the pane configurations.

    :param window: The tmux window to set up.
    :param panes: List of pane configurations.
    :param root: Optional root directory for start_directory.
    """
    if not panes:
        return

    first_pane = window.attached_pane
    first_pane.send_keys(panes[0]["command"])

    for pane_config in panes[1:]:
        new_pane = window.split_window(vertical=False, start_directory=root)
        new_pane.send_keys(pane_config["command"])

    window.select_layout("even-horizontal")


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

    # Since at least one window is guaranteed by validation
    first_win_config = config["windows"][0]
    first_window = session.new_window(
        window_name=first_win_config["name"], start_directory=root
    )

    # Kill the default initial window
    session.windows[0].kill_window()

    # Set up panes for the first window
    _setup_panes(first_window, first_win_config["panes"], root)

    # Create and set up remaining windows
    for win_config in config["windows"][1:]:
        window = session.new_window(
            window_name=win_config["name"], start_directory=root
        )
        _setup_panes(window, win_config["panes"], root)