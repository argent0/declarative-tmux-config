# Tutorial: Setting Up a Python CLI Tool Project

This tutorial focuses on the initial setup of a Python project for building a Command-Line Interface (CLI) tool. We'll assume you're comfortable with Python basics, such as writing functions and using modules. The goal is to create a structured, maintainable project that can be easily installed, tested, and distributed. We'll use modern best practices, including Poetry for dependency management (a popular alternative to pip and virtualenv), Click for argument parsing (it's simple and powerful), and pytest for testing.

By the end, you'll have a basic CLI tool that you can expand with your own functionality.

## Step 1: Install Required Tools
Before starting, ensure you have Python 3.8+ installed. You'll also need Poetry for managing dependencies and packaging—it's easier than manual `requirements.txt` files.

- Install Poetry globally:
  ```
  pip install poetry
  ```
  (Or use your package manager, e.g., `brew install poetry` on macOS.)

Poetry handles virtual environments automatically, so no need for `venv` separately.

## Step 2: Create the Project Directory
Start by creating a new directory for your project. Let's name our example CLI tool `mycli` (replace with your tool's name).

```
mkdir mycli
cd mycli
```

Initialize a Git repository for version control:
```
git init
```

Create a `.gitignore` file to ignore unnecessary files (e.g., virtual envs, pyc files). You can use a template from GitHub:
```
curl -o .gitignore https://raw.githubusercontent.com/github/gitignore/main/Python.gitignore
```

## Step 3: Set Up Poetry
Initialize the project with Poetry. This creates a `pyproject.toml` file, which replaces `setup.py` for modern Python packaging.

```
poetry init
```

Follow the prompts:
- Package name: `mycli`
- Version: `0.1.0`
- Description: A short description of your CLI tool.
- Author: Your name <your.email@example.com>
- License: e.g., MIT
- Python compatibility: ^3.8
- Dependencies: Skip for now; we'll add them next.

Poetry will generate `pyproject.toml` looking something like this:
```toml
[tool.poetry]
name = "mycli"
version = "0.1.0"
description = "A simple Python CLI tool"
authors = ["Your Name <your.email@example.com>"]
license = "MIT"
readme = "README.md"

[tool.poetry.dependencies]
python = "^3.8"

[build-system]
requires = ["poetry-core"]
build-backend = "poetry.core.masonry.api"
```

## Step 4: Add Dependencies
For a CLI tool, we'll need:
- `click`: For parsing CLI arguments and commands.
- `pytest`: For testing (as a dev dependency).

Add them via Poetry:
```
poetry add click
poetry add --group dev pytest
```

This updates `pyproject.toml` and creates a `poetry.lock` file for reproducible installs.

Activate the virtual environment:
```
poetry shell
```
Now, any commands you run (like `python`) will use this env.

## Step 5: Set Up Project Structure
Organize your files like this for a clean, scalable project:

```
mycli/
├── mycli/          # Source code package
│   ├── __init__.py
│   └── main.py     # Main CLI logic
├── tests/          # Unit tests
│   └── test_main.py
├── pyproject.toml
├── poetry.lock
├── README.md
└── .gitignore
```

Create these manually:
```
mkdir mycli
touch mycli/__init__.py
touch mycli/main.py
mkdir tests
touch tests/test_main.py
touch README.md
```

## Step 6: Configure CLI Entry Point
In `pyproject.toml`, add an entry point so your tool can be run as a command after installation (e.g., `mycli --help`).

Add this section:
```toml
[tool.poetry.scripts]
mycli = "mycli.main:cli"
```

This points to a `cli` function in `mycli/main.py`.

## Step 7: Write Basic CLI Code
In `mycli/main.py`, add a simple Click-based CLI:

```python
import click

@click.command()
@click.argument('name')
def greet(name):
    """Greet someone by name."""
    click.echo(f"Hello, {name}!")

@click.group(invoke_without_command=True)
@click.pass_context
def cli(ctx):
    """My CLI Tool - A simple example."""
    if ctx.invoked_subcommand is None:
        click.echo(ctx.get_help())
    else:
        click.echo(f"Running {ctx.invoked_subcommand}")

cli.add_command(greet)

if __name__ == '__main__':
    cli()
```

- `@click.group()` sets up a command group for subcommands.
- `@click.command()` defines a subcommand (e.g., `mycli greet John`).
- This is a minimal example; expand with more commands as needed.

In `__init__.py`, you can add version info:
```python
__version__ = "0.1.0"
```

## Step 8: Add Tests
In `tests/test_main.py`, write a basic test using pytest:

```python
from click.testing import CliRunner
from mycli.main import cli

def test_greet():
    runner = CliRunner()
    result = runner.invoke(cli, ['greet', 'World'])
    assert result.exit_code == 0
    assert 'Hello, World!' in result.output
```

Run tests with:
```
pytest
```

## Step 9: Create Documentation
In `README.md`, add usage instructions:

```markdown
# MyCLI

A simple Python CLI tool.

## Installation

```bash
pip install .
```

Or with Poetry:
```bash
poetry install
```

## Usage

```bash
mycli greet <name>
```

Example:
```bash
mycli greet World
# Output: Hello, World!
```
```

Also, update `pyproject.toml` to reference `README.md`.

## Step 10: Install and Test Locally
Install your package locally:
```
poetry install
```

Now, run your CLI:
```
mycli --help
mycli greet Alice
```

If everything works, commit to Git:
```
git add .
git commit -m "Initial project setup"
```

## Next Steps
- **Packaging for Distribution**: Use `poetry build` to create wheels/sdists, and `poetry publish` to upload to PyPI.
- **Advanced Features**: Add more Click options, handle errors, or integrate logging.
- **CI/CD**: Set up GitHub Actions for testing.
- **Customization**: If you prefer argparse over Click, replace it—but Click is recommended for complex CLIs.

This setup provides a solid foundation. Experiment and iterate! If you encounter issues, check Poetry docs or Click's excellent examples.