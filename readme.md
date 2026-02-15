# declarative-tmux-session

A tool to create tmux sessions using a declarative YAML configuration.

## Description

"declarative-tmux-session" is a command-line tool that allows users to define and create tmux sessions using a simple YAML configuration file. This tool simplifies the process of setting up complex tmux environments by allowing users to specify windows, panes, and commands in a structured format.

The tool is written in C++ and uses the `yaml-cpp` library to parse configuration files. It interacts directly with `tmux` via system calls to set up the session, windows, and panes.

## Requirements

- C++17 compiler (e.g., g++)
- `yaml-cpp` library
- `tmux` installed and in your PATH

### Installing Dependencies (Linux/Ubuntu)

```bash
sudo apt-get install libyaml-cpp-dev tmux
```

## Installation

1. Clone the repository:
   ```bash
   git clone https://github.com/yourusername/declarative-tmux-session.git
   cd declarative-tmux-session
   ```

2. Compile the project:
   ```bash
   g++ -o tmux_manager main.cpp config_parser.cpp tmux_manager.cpp -lyaml-cpp
   ```

## Usage

Run the tool by providing the path to your YAML configuration file:

```bash
./tmux_manager path/to/your/config.yaml
```

### Sample YAML Configuration

```yaml
session_name: my_session
root: ~/projects/my_project
windows:
  - name: editor
    panes:
      - command: nvim
      - command: htop
  - name: server
    panes:
      - command: python3 -m http.server
      - command: tail -f /var/log/syslog
```

This configuration will create a tmux session named "my_session" with two windows:
- "editor" window with two panes running `nvim` and `htop`.
- "server" window with two panes running a simple HTTP server and tailing the syslog.

To attach to the session after creation:
```bash
tmux attach -t my_session
```

### Error Handling

- If a session with the same name already exists, the tool will report an error and exit.
- The tool expands environment variables and tilde (`~`) in the `root` path using `wordexp`.
- YAML configuration is validated for required fields.

## Project Structure

- `main.cpp`: Entry point, handles command-line arguments.
- `config_parser.cpp` / `.h`: Handles loading and validating the YAML configuration.
- `tmux_manager.cpp` / `.h`: Manages the creation of tmux sessions, windows, and panes.

## Version

0.2.0 (C++ Rewrite)

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
