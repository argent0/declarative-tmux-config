use anyhow::{anyhow, Context, Result};
use clap::Parser;
use serde::Deserialize;
use std::process::Command;

#[derive(Debug, Deserialize, PartialEq)]
struct Pane {
    command: String,
}

#[derive(Debug, Deserialize, PartialEq)]
struct Window {
    name: String,
    panes: Vec<Pane>,
}

#[derive(Debug, Deserialize, PartialEq)]
struct Config {
    session_name: String,
    root: Option<String>,
    windows: Vec<Window>,
}

#[derive(Parser)]
#[command(author, version, about, long_about = None)]
struct Args {
    /// Path to the YAML configuration file
    config_file: String,
}

fn main() -> Result<()> {
    let args = Args::parse();
    let config_content = std::fs::read_to_string(&args.config_file)
        .with_context(|| format!("Failed to read config file: {}", args.config_file))?;
    
    let config: Config = parse_config(&config_content)?;

    if config.windows.is_empty() {
        return Err(anyhow!("'windows' list cannot be empty."));
    }

    create_session(config)?;

    Ok(())
}

fn parse_config(content: &str) -> Result<Config> {
    serde_yaml::from_str(content).context("Failed to parse YAML configuration")
}

fn execute_tmux_command(args: &[&str]) -> Result<()> {
    let status = Command::new("tmux")
        .args(args)
        .status()
        .context(format!("Failed to execute tmux command: tmux {:?}", args))?;

    if !status.success() {
        return Err(anyhow!("tmux command failed: tmux {:?}", args));
    }
    Ok(())
}

fn create_session(config: Config) -> Result<()> {
    let session_name = &config.session_name;

    // Check if session exists
    let has_session = Command::new("tmux")
        .args(["has-session", "-t", session_name])
        .output()
        .is_ok_and(|out| out.status.success());

    if has_session {
        return Err(anyhow!("A tmux session named '{}' already exists.", session_name));
    }

    // Expand root path
    let expanded_root = config.root.as_ref().map(|r| {
        shellexpand::full(r).map(|s| s.into_owned())
    }).transpose().context("Failed to expand root path")?;

    let root_dir = expanded_root.as_deref().unwrap_or(".");

    // Create session (detached)
    execute_tmux_command(&["new-session", "-d", "-s", session_name, "-c", root_dir])?;

    // Create windows
    for (i, window) in config.windows.iter().enumerate() {
        if i == 0 {
            // Rename the default window created with the session
            execute_tmux_command(&["rename-window", "-t", &format!("{}:0", session_name), &window.name])?;
        } else {
            execute_tmux_command(&["new-window", "-t", &format!("{}:", session_name), "-n", &window.name, "-c", root_dir])?;
        }

        setup_panes(session_name, &window.name, &window.panes, root_dir)?;
    }

    Ok(())
}

fn setup_panes(session_name: &str, win_name: &str, panes: &[Pane], root_dir: &str) -> Result<()> {
    if panes.is_empty() {
        return Ok(());
    }

    let target_window = format!("{}:{}", session_name, win_name);

    // First pane: send keys to the existing first pane (.0)
    let first_pane_target = format!("{}.0", target_window);
    execute_tmux_command(&["send-keys", "-t", &first_pane_target, &panes[0].command, "C-m"])?;

    // Additional panes
    for pane in panes.iter().skip(1) {
        execute_tmux_command(&["split-window", "-h", "-t", &target_window, "-c", root_dir])?;
        execute_tmux_command(&["send-keys", "-t", &target_window, &pane.command, "C-m"])?;
    }

    // Layout
    execute_tmux_command(&["select-layout", "-t", &target_window, "even-horizontal"])?;

    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_parse_valid_config() {
        let yaml = r#"
session_name: test_session
root: /tmp
windows:
  - name: editor
    panes:
      - command: nvim
      - command: htop
"#;
        let config = parse_config(yaml).unwrap();
        assert_eq!(config.session_name, "test_session");
        assert_eq!(config.root, Some("/tmp".to_string()));
        assert_eq!(config.windows.len(), 1);
        assert_eq!(config.windows[0].name, "editor");
        assert_eq!(config.windows[0].panes.len(), 2);
        assert_eq!(config.windows[0].panes[0].command, "nvim");
    }

    #[test]
    fn test_parse_config_no_root() {
        let yaml = r#"
session_name: test_session
windows:
  - name: editor
    panes:
      - command: nvim
"#;
        let config = parse_config(yaml).unwrap();
        assert_eq!(config.root, None);
    }
}
