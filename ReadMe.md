<p align="center">
  <img src="docs/images/banner.png" alt="SwiftShell" width="720">
</p>

<p align="center">
  <a href="https://github.com/"><img src="https://img.shields.io/badge/OS-Linux-fcc624?style=flat-square&logo=linux&logoColor=black"></a>
  <a href="https://github.com/"><img src="https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white"></a>
  <img src="https://img.shields.io/badge/version-1.0.0-cba6f7?style=flat-square">
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-yellow?style=flat-square"></a>
</p>

<p align="center">
  <b>A Unix shell built from scratch in C — with an app store, a plugin system,<br>real-time Linux observability and a theme engine.</b>
</p>

---

SwiftShell started as an experiment: parse a command, dispatch it, run it with `fork()` + `execvp()`. It grew into a small, modular developer environment where the shell core stays tiny and everything else — dashboards, plugins, integrations — plugs into it.

Anything SwiftShell doesn't recognize is handed straight to Linux, so your normal tools keep working.

---

## Screenshots

<p align="center">
  <img src="docs/images/swiftop.png" width="32%" alt="swifTop">
  <img src="docs/images/spotify.png" width="32%" alt="spotify">
  <img src="docs/images/clock.png" width="32%" alt="clock">
</p>

<p align="center">
  <img src="docs/images/session.png" width="60%" alt="SwiftShell session">
</p>

---

## Apps

Long-running, interactive terminal interfaces. Launch from the prompt, e.g. `explorer`.

| App | What it is |
| --- | --- |
| `swifTop` | Real-time Linux monitor — CPU, RAM, disk, processes, threads, history graphs |
| `spotify` | Spotify dashboard with keyboard playback controls and ASCII album art |
| `clock` | Clock, timer and stopwatch |
| `calendar` | Month calendar with prev/next navigation |
| `explorer` | Keyboard-driven filesystem explorer |

## Plugins

Single-shot commands, registered in a plugin registry — the shell core contains no plugin-specific logic.

| Plugin | What it does |
| --- | --- |
| `swiftsays` | SwiftShell mascot says things |
| `notes` | Persistent local notes in `~/.local/share/swiftshell/` |
| `ask` | Local AI assistant powered by Ollama (`llama3:8b`) |
| `github` | Users, repos, issues and releases |
| `weather` | Weather forecast via wttr.in |
| `ascii` | Image → ASCII art |
| `neofetch` | System information with logo |
| `music` | Local audio playback via mpv |
| `dvd` | DVD screensaver |
| `theme` | Persistent runtime themes: catppuccin, dracula, gruvbox, nord, mono |

```text
SwiftShell ❯ plugins          # list every plugin
SwiftShell ❯ apps             # list every app
SwiftShell ❯ notes add ship it
SwiftShell ❯ ask what does fork do
SwiftShell ❯ github repo torvalds/linux
SwiftShell ❯ swiftsays hi
```

---

## Install

**Requires:** Linux, GCC, Make, cJSON, curl.
**Optional:** `mpv` (music), `playerctl` + Spotify (spotify), `ollama` (ask).

```bash
git clone <your-repo-url> && cd SwiftShell
./install.sh            # or: make && sudo make install
```

Then run `swift` from anywhere. Uninstall with `sudo make uninstall`.

```bash
# Arch / EndeavourOS
sudo pacman -S base-devel cjson curl
# Debian / Ubuntu
sudo apt install build-essential libcjson-dev curl
```

---

## Architecture

```text
               ┌──────────┐
   input  ──▶  │  parser  │ ──▶ ┌────────────┐ ──▶ builtins (cd, exit, apps, plugins)
               └──────────┘     │ dispatcher │ ──▶ plugins   (github, weather, notes, …)
                                └────────────┘ ──▶ apps      (swifTop, spotify, clock, …)
                                                ──▶ executor  ──▶ fork() + execvp() ──▶ Linux
```

The core knows how to parse, dispatch and execute. It does not know how GitHub, Spotify, notes storage or `/proc` metrics work — those live in their own modules:

```text
SwiftShell/
├── src/            # shell core: parser, dispatcher, executor, managers, theme
├── src/services/   # shared services: terminal I/O, HTTP, JSON, local AI
├── apps/           # swifTop, spotify, clock, calendar, explorer
├── plugins/        # swiftsays, notes, ask, github, weather, ascii, dvd, neofetch, music, theme
├── docs/images/    # screenshots
├── install.sh · Makefile
└── ReadMe.md
```

Notes and theme preferences live outside the binary (`~/.local/share/swiftshell/`, `~/.swiftshell_theme`), so updates never touch your data.

---

**SwiftShell v1.0.0** — 5 apps · 10 plugins · MIT licensed.