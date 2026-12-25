<img src="assets/icon.svg" width="64" height="64" alt="">

# Gaming cafe

Created in [Sparky](https://sparky.invalid).

A first-person PC game: run a small gaming cafe, build PCs part by part, serve customers and grow. 30 levels, saved progress, and LAN play for up to 4 people with automatic room discovery. Kid-friendly.

## Play

1. Download the zip from [Releases](../../releases/latest) and unzip it.
2. Open `GamingCafe.exe`. The app is not code-signed, so Windows may show a warning the first time.

Needs Windows 10 or 11 and graphics with OpenGL 4.5. If it runs slowly, choose Low under Settings.

WASD walk, Shift run, E use, 1-3 tools, Tab storage, R move, X put away, Esc menu. Saves are in `%LOCALAPPDATA%\GamingCafe`.

**LAN:** the host presses Esc and picks "Open room for LAN friends". Friends pick "Join LAN Room" in the main menu. No internet, address or password needed.

## Build

`bash build.sh` with g++ (C++20). Set `GC` to a folder holding the libraries listed in `CREDITS.txt`. `data/tex.pack` is too big for git, so copy it from the release zip.

Third-party work is listed in `CREDITS.txt`.
