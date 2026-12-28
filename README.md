[![li](https://uxwing.com/wp-content/themes/uxwing/download/brands-and-social-media/github-icon.png)](https://github.com/owenb135)
[![logo](https://img.shields.io/badge/DOWNLOAD%20-brightgreen?style=for-the-badge)](https://github.com/Owenb135/THE-MULTIVERSE/releases#release-latest)
[![How to run](https://img.shields.io/badge/How%20to%20run-brightgreen?style=for-the-badge)](#how-to-run)
[![Add your game](https://img.shields.io/badge/Add%20your%20game!-brightgreen?style=for-the-badge)](#add-your-game)
[![Gallary](https://img.shields.io/badge/Gallary-brightgreen?style=for-the-badge)](#gallery)

# 🎄 THE MULTIVERSE: CHRISTMAS EDITION (C++ Project)

Welcome to **THE MULTIVERSE**, a console-based C++ game collection dressed up for the holidays.
This seasonal edition brings Christmas visuals and copy to the menus and mini-games while keeping their gameplay rules intact.

---

## Christmas Trailer

The preview plays inline; select it to open the full-resolution trailer:

[![Auto-playing Christmas trailer preview](Screenshots/christmas-trailer-preview.gif)](https://github.com/user-attachments/assets/a3841621-093e-4730-9ae2-676949929d73)

---

## 📌 About the Project

This project is a **stable-stage multi-game program** built in C++, with a seasonal Christmas presentation.
It runs in the terminal and uses text input/output for gameplay.

The goal of this project is to:

- Practice C++ programming
- Build simple game logic systems
- Experiment with interactive storytelling
- Learn structuring larger programs

---

## Features

Main menu:

- **[1] Santa's Secret Number** — number-guessing mini-game with basic RNG
- **[2] Holiday Personality Cabin** — opens the personality submenu
- **[3] North Pole RPG** — a winter-themed RPG battle flow (`rpg_game`)
- **[4] Reindeer Tasks** — keep track of the North Pole delivery list
- **[5] Coder's Ttype** — track coding sessions at the elf workshop
- **[6] TetrisX: Gift Stack** — holiday-styled TetrisX, created by [@iibram](https://github.com/iibram) and upgraded by [@Owenb135](https://github.com/Owenb135)
- **[7] Santa's Snake** — collect presents in a winter-themed Snake game
- **[8] Christmas Pong** — return Santa's snowball to the elf; first to 20 points wins

Holiday personality submenu:

- **[1] North Pole Guest List** — user-specific holiday prompts
- **[2] Eli's Elf Workshop** — character dialogue / story sandbox
- **[3] Tyler's Toy Shop** — interactive text module
- **[4] Winter System Error Sandbox** — snowy error / sandbox demo
- **[5] Jason's Snow Day Sandbox** — additional winter-themed module
- **[0] Return to the Christmas menu**

Seasonal presentation:

- Christmas-themed startup, menus, mini-game instructions, HUDs, game boards, and module dialogue
- Gameplay rules and controls are unchanged; the holiday presentation is a separate seasonal layer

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

The screenshots below show the original game layouts; the running Christmas edition adds the seasonal visuals and copy described above.

### Main Menu
<img src="Screenshots/main-menu.png" alt="Main Menu" width="600">

This is the gateway to the whole Multiverse. Choose a holiday-themed module and decide where the adventure begins.

### Snake
<img src="Screenshots/snake.png" alt="Snake" width="600">

Santa's reindeer trail gathers presents through a snowy maze. The tail keeps growing, and one wrong turn ends the run.

### TetrisX
<img src="Screenshots/tetrisx.png" alt="TetrisX" width="600">

Festive gift-colored blocks drop from the top while the next piece waits in the corner. Every cleared line sparkles.

### Guessing Game
<img src="Screenshots/guessing-game.png" alt="Guessing Game" width="600">

Pick a difficulty, from a gentle 1 to 50 up to a four-digit gift-lock code, and help Santa find the number.

### RPG Battle
<img src="Screenshots/rpg-battle.png" alt="RPG Battle" width="600">

A wild Goblin appears in Wave 1. Attack, defend, drink a potion or run away, and every choice can change the fight.

## Post-Christmas Cleanup

To remove the Christmas theme while keeping Pong, revert [PR #64](https://github.com/Owenb135/THE-MULTIVERSE/pull/64) first, then [PR #62](https://github.com/Owenb135/THE-MULTIVERSE/pull/62). PR #62 is the broad seasonal reskin; PR #64 adds the Snake holiday visuals, trailer preview, and version 1.5.1. Keep [PR #61](https://github.com/Owenb135/THE-MULTIVERSE/pull/61) for the Pong game. Revert PR #61 too only if you want Pong removed.
