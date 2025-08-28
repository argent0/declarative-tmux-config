Think carefully, take your time, and ensure accuracy.

Generate an evaluation rubric for the project, including criteria such as functionality, usability, code quality, and documentation.

Make sure your code achieves good marks in all the rubric categories.

Do not output anything other than the source files.

Implement the following project:


```yaml
project:
  name: "declarative-tmux-session"
  short_description: "A tool to create tmux sessions using a declarative YAML configuration."
  version: "0.1.0"
  description: |
    "declarative-tmux-session" is a command-line tool that allows users to 
    define and create tmux sessions using a simple YAML configuration file.
    This tool simplifies the process of setting up complex tmux environments by
    allowing users to specify windows, panes, and commands in a structured
    format.
  source_code:
    language:
      name: "Python"
      version: "3.8+"
      features:
        - "Typing Annotations"
        - "F-Strings"
      source_files:
        - "main.py"
        - "config_parser.py"
        - "tmux_manager.py"
        - "utils.py"
      dependencies:
        - "PyYAML"
        - "libtmux"
  sample_usage:
    description: "Example YAML configuration for a tmux session"
    code: |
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
