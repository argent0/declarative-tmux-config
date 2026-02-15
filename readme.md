# declarative-tmux-config

A tool to create tmux sessions using a declarative YAML configuration.

## Description

`declarative-tmux-config` is a command-line tool that allows you to define and manage tmux sessions using a simple YAML configuration file. This tool simplifies setting up complex tmux environments by allowing you to specify windows, panes, and commands in a structured format.

The tool is written in Rust for performance, safety, and maintainability.

## Requirements

- [Rust](https://www.rust-lang.org/tools/install) (latest stable)
- `tmux` installed and available in your `PATH`

## Installation

### From Source

1. Clone the repository:
   ```bash
   git clone https://github.com/argent0/declarative-tmux-config.git
   cd declarative-tmux-config
   ```

2. Build and install using `cargo`:
   ```bash
   cargo install --path .
   ```

### Building only

If you just want to build the binary without installing it globally:
```bash
cargo build --release
```
The binary will be located at `./target/release/declarative-tmux-config`.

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

0.1.0 (Rust Rewrite)

## License

This project is licensed under the MIT License.
