[![li](https://uxwing.com/wp-content/themes/uxwing/download/brands-and-social-media/github-icon.png)](https://github.com/owenb135)
[![logo](https://img.shields.io/badge/DOWNLOAD%20-brightgreen?style=for-the-badge)](https://github.com/Owenb135/THE-MULTIVERSE/releases)
[![How to run](https://img.shields.io/badge/How%20to%20run-brightgreen?style=for-the-badge)](#how-to-run)
[![Add your game](https://img.shields.io/badge/Add%20your%20game!-brightgreen?style=for-the-badge)](#add-your-game)
[![Gallary](https://img.shields.io/badge/Gallary-brightgreen?style=for-the-badge)](#gallery)

# 🌌 THE MULTIVERSE (C++ Project)

Welcome to **THE MULTIVERSE**, a console-based C++ game collection created as a fun open source project.  
It includes multiple mini-games, interactive story sections, and simple RPG-style battles.

---

## 📌 About the Project

This project is a **stable-stage multi-game program** built in C++.  
It runs in the terminal and uses text input/output for gameplay.

The goal of this project is to:

- Practice C++ programming
- Build simple game logic systems
- Experiment with interactive storytelling
- Learn structuring larger programs

---

## Features

Main menu:

- **[1] Guessing Game** — number-guessing mini-game with basic RNG
- **[2] Personality Modules** — opens the personality submenu
- **[3] Text-Based RPG Engine** — RPG-style battle flow (`rpg_game`)
- **[4] Reptor Tasks** — task mini-game module
- **[5] Coder's Ttype** — typing-oriented module
- **[6] TetrisX** - A Tetris game created by [@iibram](https://github.com/iibram) and upgraded by [@Owenb135](https://github.com/Owenb135)
- **[7] Snake** - A simple Snake game using the same style as **TetrisX**
- **[8] Pong** — play to 20 points against a computer-controlled paddle with W/S controls

Personality submenu:

- **[1] User Verification** — user-specific interactive prompts
- **[2] Eli's Crazy Program** — character dialogue / story sandbox
- **[3] Tyler's Module** — interactive text module
- **[4] Runtime System Error Sandbox** — error / sandbox demo
- **[5] Jason's Sandbox** — additional sandbox module
- **[0] Return to the main menu**

Cross-cutting:

- Separate main and personality module menus
- Background music via SFML (`rsc/music/`)
- Optional self-update for Debian/Ubuntu `.deb`, RPM, extracted Linux archive, and Windows ZIP installations
- Linux CPack outputs: `.deb`, `.rpm`, and `.tar.gz`

The updater checks the project manifest and only offers updates newer than the
running app. Debian and RPM packages are validated before using APT or DNF/Zypper
with an authentication prompt. Extracted Linux archives and Windows ZIP builds
are updated in place only when their installation directory contains the version
marker. Those installs must be writable by the current user.

---

## How to Run

### Simple way - Linux

1. Download the package matching your distribution from [GitHub Releases](https://github.com/Owenb135/THE-MULTIVERSE/releases).
2. Use `.deb` on Debian/Ubuntu, `.rpm` on RPM-based distributions, or `.tar.gz` for manual installation.
   The updater supports package-managed Debian/Ubuntu and RPM installations,
   writable extracted Linux archives, and writable extracted Windows ZIP builds.

### Manual Linux installation

1. Extract the `.tar.gz` package.
2. Run `bin/MultiverseApp` from the extracted directory.
3. If the binary reports missing shared libraries, install the matching runtime libraries for your distribution or build from source.

> Check the error and write it down into issues tab, please (Github account needed)

### Advanced way (optional)

If you want to build from source instead of using a release executable:

```bash
git clone https://github.com/Owenb135/THE-MULTIVERSE.git
cd THE-MULTIVERSE
cmake -S . -B .build
cmake --build .build
./.build/MultiverseApp
```

SFML 2 audio support is optional. If a compatible SFML 2 development package is
not found (including when only SFML 3 is installed), the project builds without
audio.

### Build requirements

These are only needed if you build from source. (Windows users who download a release `.exe` do not need to install these dependencies.)

- C++20 compiler (g++, clang++, or Visual Studio)
- CMake 3.12 or higher
- SFML 2 development libraries for audio (optional; SFML 3 is not yet supported)

### Linux package install example

For Ubuntu/Debian:

```bash
sudo apt update
sudo apt install build-essential cmake libsfml-dev
```

On distributions where `libsfml-dev` provides SFML 3, the application still
builds, but without audio. Install an SFML 2 development package to enable audio.

### Windows release usage

For Windows users, download the latest main-branch build archive from
[GitHub](https://github.com/Owenb135/THE-MULTIVERSE/releases/download/latest/TheMultiverse-Windows.zip).

1. Extract `TheMultiverse-Windows.zip`.
2. Run `MultiverseApp.exe` from the extracted folder.

---

## Add Your Game

If you would like to add you game go to the [games](https://github.com/Owenb135/THE-MULTIVERSE/discussions/7) discussion to talk about it

## Good First Issues

Looking to make your first contribution? Check out our [Good First Issues](https://github.com/Owenb135/THE-MULTIVERSE/issues?q=is%3Aissue%20is%3Aopen%20label%3A%22good%20first%20issue%22) and find an issue that suits you.

Good luck, and happy contributing!

## ⚠️ Notes

Input is case-sensitive in some areas.
The program is text-based (no GUI).

---

## Contrubutors

<a href="https://github.com/owenb135/THE-MULTIVERSE/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=owenb135/THE-MULTIVERSE" alt="Contributors" />
</a>

## Credit

[Patorjk's TAAG Tool](https://patorjk.com/software/taag/) for ASCII text generation

[@iibram](http://www.github.com/iibram) for the making of TetrisX

## 👨‍💻 Author

- "I have fun with coding because I can turn my imagination into reality."
     -Owen

---

## 🚀 Future Ideas

- Save system
- Better combat mechanics
- Improved AI system
- Cleaner UI/menu system
- Better Code quality
- Better music

## Legal

(c) 2026 Owenb135

This project is licensed under Apache 2.0.

TetrisX is a project licensed under MIT.



## Gallery

### Main Menu
<img src="Screenshots/main-menu.png" alt="Main Menu" width="600">

This is the gateway to the whole Multiverse. One menu, eleven different worlds, and you decide where the adventure begins.

### Snake
<img src="Screenshots/snake.png" alt="Snake" width="600">

A tiny green snake chasing a red apple. The walls are close, the tail keeps growing, and one wrong turn ends the run.

### TetrisX
<img src="Screenshots/tetrisx.png" alt="TetrisX" width="600">

Colourful blocks drop from the top while the next piece waits in the corner. Every cleared line feels like a small victory.

### Guessing Game
<img src="Screenshots/guessing-game.png" alt="Guessing Game" width="600">

Pick a difficulty, from a gentle 1 to 50 up to a tough 4-digit code, and try to read the computer's mind.

### RPG Battle
<img src="Screenshots/rpg-battle.png" alt="RPG Battle" width="600">

A wild Goblin appears in Wave 1. Attack, defend, drink a potion or run away, and every choice can change the fight.
