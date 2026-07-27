# SwiftShell

<p align="center">
  <b>A modular, terminal-native developer environment written from scratch in C.</b>
</p>

<p align="center">
  Unix processes • Linux observability • Plugin architecture • Terminal UIs • Local AI
</p>

---

SwiftShell started as an experiment in building a Unix shell from first principles: parsing commands, dispatching them, and managing processes with `fork()` and `execvp()`.

It eventually grew into something larger.

Alongside normal Unix commands, SwiftShell provides its own **plugin system**, **interactive terminal applications**, **real-time Linux observability**, integrations with developer services, and a persistent theme engine — while keeping the shell core small and modular.

```text
SwiftShell ❯ apps
swifTop  - Real-time Linux system monitor
spotify  - Spotify terminal dashboard
clock    - Clock, timer and stopwatch
calendar - Terminal calendar
explorer - Terminal file explorer

SwiftShell ❯ plugins
swiftsays - SwiftShell mascot
notes     - Note manager
ask       - Local AI assistant
github    - GitHub CLI
weather   - Weather information
ascii     - ASCII image renderer
dvd       - DVD screensaver
neofetch  - System information
music     - Local music player
theme     - Theme manager
```

SwiftShell is not intended to replace Bash. It explores what can be built **on top of traditional shell concepts** when the shell itself becomes an extensible developer environment.

---

## Highlights

### Custom Unix Shell

The core shell is implemented in C and handles:

- interactive command parsing
- command dispatch
- built-in commands
- process creation
- external program execution
- plugin discovery
- application discovery

Commands that do not belong to SwiftShell are delegated directly to the operating system.

```text
SwiftShell ❯ pwd
/home/user/projects

SwiftShell ❯ cd ..

SwiftShell ❯ ls

SwiftShell ❯ git status
```

External commands are executed using the traditional Unix `fork()` + `execvp()` process model.

---

### SwifTop

SwiftShell includes its own real-time Linux system monitor.

SwifTop reads Linux system information and presents it through an interactive terminal dashboard.

It monitors:

- CPU utilization
- memory usage
- disk statistics
- processes
- threads
- historical metrics

Terminal widgets and graphs provide continuously updating system information without leaving SwiftShell.

---

### Interactive Applications

Not every feature fits naturally into a single command.

SwiftShell therefore separates **applications** from **plugins**.

Applications are longer-running interactive terminal interfaces:

| Application | Purpose |
| --- | --- |
| `swifTop` | Linux observability and system monitoring |
| `spotify` | Spotify playback dashboard and controls |
| `clock` | Clock, timer and stopwatch |
| `calendar` | Interactive calendar |
| `explorer` | Keyboard-driven filesystem explorer |

Launch any application directly from the shell:

```text
SwiftShell ❯ explorer
```

---

### Plugin System

Smaller features are implemented as independently registered plugins.

The dispatcher discovers plugins through the plugin registry rather than containing plugin-specific logic.

| Plugin | Purpose |
| --- | --- |
| `swiftsays` | ASCII mascot and message renderer |
| `notes` | Persistent local notes |
| `ask` | Ollama-powered local AI assistant |
| `github` | GitHub users, repositories, issues and releases |
| `weather` | Weather information |
| `ascii` | Image-to-ASCII conversion |
| `dvd` | Terminal DVD screensaver |
| `neofetch` | System information display |
| `music` | Local audio playback |
| `theme` | Persistent runtime themes |

This keeps the shell core independent from the features built on top of it.

---

## Architecture

```text
                            SwiftShell
                                │
                         ┌──────▼──────┐
                         │  Shell Loop │
                         └──────┬──────┘
                                │
                         ┌──────▼──────┐
                         │   Parser    │
                         └──────┬──────┘
                                │
                         ┌──────▼──────┐
                         │ Dispatcher  │
                         └──────┬──────┘
                                │
              ┌─────────────────┼─────────────────┐
              │                 │                 │
        ┌─────▼─────┐     ┌─────▼─────┐     ┌─────▼─────┐
        │ Built-ins │     │  Plugins  │     │   Apps    │
        └───────────┘     └───────────┘     └───────────┘
              │                 │                 │
          cd / exit          GitHub            SwifTop
          apps               Weather           Spotify
          plugins            Ollama            Clock
                             Notes             Calendar
                             Music             Explorer
                             Theme
                                │
                                │ command not handled?
                                ▼
                         ┌──────────────┐
                         │   Executor   │
                         └──────┬───────┘
                                │
                          fork + execvp
                                │
                                ▼
                              Linux
```

The shell core knows how to **parse, dispatch and execute**.

It does not need to know how GitHub works, how Spotify works, how notes are stored, or how SwifTop gathers metrics.

Those responsibilities belong to their respective modules.

---

## GitHub Integration

SwiftShell can retrieve GitHub information directly from the terminal.

```bash
github user <username>
github repo <owner/repository>
github issues <owner/repository>
github releases <owner/repository>
```

For example:

```text
SwiftShell ❯ github user torvalds

SwiftShell ❯ github repo torvalds/linux
```

HTTP communication, JSON parsing, formatting and GitHub models are kept in separate modules.

---

## Local AI

SwiftShell integrates with a locally running Ollama installation.

```text
SwiftShell ❯ ask explain what fork does in Linux
```

The model runs locally through Ollama rather than requiring a hosted AI service.

The current default model is:

```text
llama3:8b
```

Ollama and the model must already be installed locally to use this plugin.

---

## Themes

SwiftShell includes a persistent runtime theme system.

Built-in themes:

```text
catppuccin
dracula
gruvbox
nord
mono
```

Switch themes without restarting:

```text
SwiftShell ❯ theme dracula
```

View available themes:

```text
SwiftShell ❯ theme list
```

The selected theme is restored the next time SwiftShell starts.

---

# Installation

SwiftShell is designed to run **natively on Linux**.

This is intentional.

Features such as SwifTop, Explorer, local audio playback, external commands and Ollama integration interact directly with the host operating system. Running SwiftShell inside a container would isolate many of the resources the project is designed to expose.

## Requirements

### Required

- Linux
- GCC
- GNU Make
- cJSON
- curl

### Optional

Some plugins require additional programs:

| Dependency | Used by |
| --- | --- |
| Ollama | `ask` |
| mpv | `music` |
| playerctl | Spotify controls |
| Spotify desktop client | `spotify` |

### Arch Linux / EndeavourOS

```bash
sudo pacman -S base-devel cjson curl
```

Optional integrations:

```bash
sudo pacman -S mpv playerctl
```

### Debian / Ubuntu

```bash
sudo apt update
sudo apt install build-essential libcjson-dev curl
```

Optional integrations:

```bash
sudo apt install mpv playerctl
```

---

## Quick Install

Clone the repository:

```bash
git clone <YOUR_REPOSITORY_URL>
cd SwiftShell
```

Run:

```bash
chmod +x install.sh
./install.sh
```

The installer builds SwiftShell and installs the executable to:

```text
/usr/local/bin/swift
```

You can then launch SwiftShell from anywhere:

```bash
swift
```

---

## Manual Installation

Build:

```bash
make
```

Run directly:

```bash
./swift
```

Or install system-wide:

```bash
sudo make install
```

Then:

```bash
swift
```

To uninstall:

```bash
sudo make uninstall
```

---

## Using SwiftShell

Once running:

```text
SwiftShell ❯
```

Normal Unix commands continue to work:

```text
SwiftShell ❯ ls
SwiftShell ❯ pwd
SwiftShell ❯ gcc --version
SwiftShell ❯ git status
```

SwiftShell built-ins include:

```text
cd
exit
apps
plugins
```

Discover available extensions with:

```text
SwiftShell ❯ apps
SwiftShell ❯ plugins
```

---

## Persistent Data

User data is kept outside the executable.

Notes are stored under:

```text
~/.local/share/swiftshell/
```

Theme preferences are stored in the user's home directory.

This means installing or updating the SwiftShell executable does not overwrite user-created notes.

---

## Project Structure

```text
SwiftShell/
│
├── include/                  # Core public interfaces
│
├── src/
│   ├── services/
│   │   ├── ai/              # Local AI service
│   │   └── http/            # HTTP utilities
│   │
│   ├── main.c
│   ├── shell.c
│   ├── parser.c
│   ├── dispatcher.c
│   ├── executor.c
│   ├── plugin_manager.c
│   ├── app_manager.c
│   └── theme.c
│
├── apps/
│   ├── swifTop/
│   ├── spotify/
│   ├── clock/
│   ├── calendar/
│   └── explorer/
│
├── plugins/
│   ├── swiftsays/
│   ├── notes/
│   ├── ask/
│   ├── github/
│   ├── weather/
│   ├── ascii/
│   ├── dvd/
│   ├── neofetch/
│   ├── music/
│   └── theme/
│
├── install.sh
├── Makefile
├── LICENSE
└── README.md
```

---

## Design

SwiftShell follows three main ideas.

### Keep the core small

The shell core is responsible for the shell itself:

```text
input → parse → dispatch → execute
```

Feature-specific behavior lives elsewhere.

### Plugins and applications solve different problems

A command such as:

```text
github repo torvalds/linux
```

does not need an interactive lifecycle, so it is a plugin.

A system monitor or file explorer does:

```text
swifTop
explorer
```

so these are applications.

Keeping the abstractions separate prevents every extension from being forced into the same model.

### Use the operating system

SwiftShell does not attempt to recreate Unix utilities.

If a command isn't a SwiftShell builtin, plugin or application, the executor hands it to Linux using `fork()` and `execvp()`.

That allows SwiftShell to remain compatible with the tools already installed on the machine.

---

## Scope

SwiftShell is **not** intended to be:

- a Bash-compatible shell
- a terminal emulator
- a Linux distribution
- a window manager

It is a systems-programming project exploring Unix processes, Linux observability, modular software architecture, networking, terminal interfaces and developer tooling.

---

## Built With

```text
C
Linux
POSIX APIs
/proc
cJSON
ANSI escape sequences
curl
Ollama
mpv
playerctl
```

---

## Version

### SwiftShell v1.0.0

The first complete release includes:

**5 interactive applications · 10 plugins · persistent themes · native Linux installation**

---

## License

SwiftShell is released under the MIT License.