# declarative-tmux-session

A tool to create tmux sessions using a declarative YAML configuration.

## Description

"declarative-tmux-session" is a command-line tool that allows users to define and create tmux sessions using a simple YAML configuration file. This tool simplifies the process of setting up complex tmux environments by allowing users to specify windows, panes, and commands in a structured format.

It supports defining a session name, an optional root directory, and multiple windows each with their own panes and commands. The tool uses `libtmux` to interact with tmux and ensures sessions are created without attaching, with even horizontal layouts for panes.

## Requirements

- Python 3.8 or higher
- Dependencies:
  - PyYAML
  - libtmux

## Installation

1. Clone the repository:
   ```
   git clone https://github.com/yourusername/declarative-tmux-session.git
   cd declarative-tmux-session
   ```

2. Install dependencies (recommended to use a virtual environment):
   ```
   python -m venv venv
   source venv/bin/activate  # On Unix-based systems
   # or venv\Scripts\activate on Windows
   pip install PyYAML libtmux
   ```

## Usage

Run the tool by providing the path to your YAML configuration file:

```
python main.py path/to/your/config.yaml
```

### Sample YAML Configuration

```yaml
session_name: my_session
root: ~/projects/my_project
windows:
  - name: editor
    panes:
      - command: vim
      - command: htop
  - name: server
    panes:
      - command: python -m http.server
      - command: tail -f /var/log/syslog
```

This configuration will create a tmux session named "my_session" with two windows:
- "editor" window with two panes running `vim` and `htop`.
- "server" window with two panes running a simple HTTP server and tailing the syslog.

To attach to the session after creation:
```
tmux attach -t my_session
```

### Error Handling

- If a session with the same name already exists, the tool will raise an error.
- The configuration is validated for required fields and types.

## Project Structure

- `main.py`: Entry point, parses arguments and orchestrates session creation.
- `config_parser.py`: Loads and validates the YAML configuration.
- `tmux_manager.py`: Handles tmux session creation using libtmux.
- `utils.py`: Placeholder for additional utilities (currently minimal).

## Version

0.1.0

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.