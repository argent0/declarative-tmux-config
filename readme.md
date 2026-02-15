# declarative-tmux-session

A tool to create tmux sessions using a declarative YAML configuration.

## Description

"declarative-tmux-session" is a command-line tool that allows users to define and create tmux sessions using a simple YAML configuration file. This tool simplifies the process of setting up complex tmux environments by allowing users to specify windows, panes, and commands in a structured format.

The tool is rewritten in Rust for better performance, safety, and maintainability.

## Requirements

- Rust (latest stable)
- `tmux` installed and in your PATH

## Installation

1. Clone the repository:
   ```bash
   git clone https://github.com/yourusername/declarative-tmux-session.git
   cd declarative-tmux-session
   ```

2. Build and install:
   ```bash
   cargo install --path .
   ```

## Usage

Run the tool by providing the path to your YAML configuration file:

```bash
declarative-tmux-config path/to/your/config.yaml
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
- The tool expands environment variables and tilde (`~`) in the `root` path.
- YAML configuration is validated for required fields.

## Version

0.3.0 (Rust Rewrite)

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
