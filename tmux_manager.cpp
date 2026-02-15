#include "tmux_manager.h"
#include <stdexcept>
#include <string>
#include <vector>
#include <optional>
#include <cstdlib>
#include <wordexp.h>

namespace {

void execute_tmux_command(const std::string& cmd) {
    int ret = std::system(cmd.c_str());
    if (ret != 0) {
        throw std::runtime_error("tmux command failed: " + cmd);
    }
}

void setup_panes(const std::string& session_name, const std::string& win_name,
                 const std::vector<Pane>& panes, const std::optional<std::string>& root_opt) {
    if (panes.empty()) {
        return;
    }

    std::string target_window = session_name + ":" + win_name;
    std::string root_cmd = root_opt ? " -c \"" + *root_opt + "\"" : "";

    // First pane
    std::string target = target_window + ".0";
    std::string cmd = "tmux send-keys -t " + target + " \"" + panes[0].command + "\" C-m";
    execute_tmux_command(cmd);

    // Additional panes
    for (size_t i = 1; i < panes.size(); ++i) {
        std::string split_cmd = "tmux split-window -h -t " + target_window + root_cmd;
        execute_tmux_command(split_cmd);

        // After split, the new pane is current, so send to window target
        cmd = "tmux send-keys -t " + target_window + " \"" + panes[i].command + "\" C-m";
        execute_tmux_command(cmd);
    }

    // Layout
    cmd = "tmux select-layout -t " + target_window + " even-horizontal";
    execute_tmux_command(cmd);
}

} // namespace

void create_session(const Config& config) {
    std::string session_name = config.session_name;

    // Check if session exists
    std::string check_cmd = "tmux has-session -t " + session_name + " > /dev/null 2>&1";
    int ret = std::system(check_cmd.c_str());
    if (ret == 0) {
        throw std::runtime_error("A tmux session named '" + session_name + "' already exists.");
    }

    // Expand root if present
    std::optional<std::string> root_dir;
    if (config.root) {
        wordexp_t exp_result;
        if (wordexp(config.root->c_str(), &exp_result, 0) != 0) {
            throw std::runtime_error("Failed to expand root path: " + *config.root);
        }
        root_dir = exp_result.we_wordv[0];
        wordfree(&exp_result);
    }

    std::string root_opt = root_dir ? "\"" + *root_dir + "\"" : "";
    std::string root_cmd = root_dir ? " -c " + root_opt : "";

    // Create session
    std::string cmd = "tmux new-session -d -s " + session_name + root_cmd;
    execute_tmux_command(cmd);

    if (config.windows.empty()) {
        return; // Though validation ensures at least one
    }

    // First window
    const auto& first_win = config.windows[0];
    cmd = "tmux new-window -t " + session_name + ": -n " + first_win.name + root_cmd;
    execute_tmux_command(cmd);

    // Kill default window
    cmd = "tmux kill-window -t " + session_name + ":0";
    execute_tmux_command(cmd);

    // Setup panes for first window
    setup_panes(session_name, first_win.name, first_win.panes, root_dir);

    // Remaining windows
    for (size_t i = 1; i < config.windows.size(); ++i) {
        const auto& win = config.windows[i];
        cmd = "tmux new-window -t " + session_name + ": -n " + win.name + root_cmd;
        execute_tmux_command(cmd);

        setup_panes(session_name, win.name, win.panes, root_dir);
    }
}
