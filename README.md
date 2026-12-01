<p align="center"> <img src="docs/logo.svg" alt="rayjack logo" width="256"> </p>

# rayjack

[![ci](https://github.com/chitvs/rayjack/actions/workflows/ci.yml/badge.svg)](https://github.com/chitvs/rayjack/actions/workflows/ci.yml)
[![release](https://img.shields.io/github/v/release/chitvs/rayjack)](https://github.com/chitvs/rayjack/releases/latest)
[![license](https://img.shields.io/github/license/chitvs/rayjack)](LICENSE)
[![play in the browser](https://img.shields.io/badge/play-in%20the%20browser-2e7d32)](https://chitvs.github.io/rayjack/)
<!-- once rayjack is in nixpkgs:
[![packaging status](https://repology.org/badge/tiny-repos/rayjack.svg)](https://repology.org/project/rayjack/versions)
-->

A blackjack game in C++ with an old style casino table drawn with [raylib](https://www.raylib.com/). It also has a console version.

<p align="center"> <img src="docs/screenshot-play.png" width="49%"> <img src="docs/screenshot-blackjack.png" width="49%"> </p>

Play it in the browser, also from a phone: https://chitvs.github.io/rayjack/

## Download

Ready to play zips for Linux, Windows and macOS (Apple Silicon) are on the [releases page](https://github.com/chitvs/rayjack/releases/latest).
Unzip and run `rayjack` (or `rayjack-cli` for the console version), keeping the `assets` folder next to it.

- Windows: SmartScreen may warn about an unknown app: choose "More info" and "Run anyway".
- macOS: the app is not signed, so the first time run `xattr -d com.apple.quarantine rayjack` in the unzipped folder.

With Nix you can play without installing anything:

```sh
nix run github:chitvs/rayjack
```

## Build

With Nix:

```sh
nix develop
make
```

Without Nix you need `g++`, `make`, `pkg-config` and raylib installed.

This builds two executables:

- `rayjack`: the raylib version
- `rayjack-cli`: the console version (no raylib needed)

Run the tests with `make test`.

`make web` builds the browser version in `build/web` (needs Emscripten).

## Play

Run the game from the project folder:

```sh
make run       # window
make run-cli   # console
```

| Key             | Action          |
|-----------------|-----------------|
| D, Enter, Space | deal a new round|
| H               | hit             |
| S               | stand           |
| X               | double          |
| P               | split           |
| R               | surrender       |
| Y, N            | insurance       |
| Up, Down, wheel | change the bet  |
| I               | rules and keys  |
| M               | sound on or off |
| Q               | quit            |

The buttons work with the mouse too.

Balance and stats are saved in `~/.local/share/rayjack/save.txt` (`%APPDATA%\rayjack\save.txt` on Windows).
When the chips run out you get a new bankroll of 1000 right away, and you choose the next bet before the deal.
In the info panel you can reset the stats and change the dealer speed.

## Credits

Card font: [Press Start 2P](https://fonts.google.com/specimen/Press+Start+2P) by CodeMan38, licensed under the SIL Open Font License 1.1 (see `assets/OFL.txt`).
