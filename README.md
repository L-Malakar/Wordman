# Word-Man
The game with mixer of word finding genre!

<div align="center">
  <img src="main/assets/graphic/game/name.png" alt="WORD-MAN" width="420">
  <br>
  <a href="https://github.com/L-Malakar/Wordman/releases/tag/0.1.1">
    <img src="main/assets/graphic/game/logo.png" alt="Word-Man logo" width="140">
  </a>
  <br>
  <a href="https://github.com/L-Malakar/Wordman/releases/download/0.1.1/Wordman_v0.1.1-windows-x64.zip">
    <img src="https://img.shields.io/badge/%E2%96%B6%20%20DOWNLOAD%20FOR%20WINDOWS-FFCC00?style=for-the-badge" alt="Download Word-Man for Windows" width="300">
  </a>
  <br><br>
  <b>Eat the dots. Dodge the ghosts. Beat the high score.</b>
  <br><br>
  <a href="https://github.com/L-Malakar/Wordman/releases/tag/0.1.1">
    <img src="https://img.shields.io/badge/version-0.1.1-E63946?style=flat-square" alt="Version 0.1.1">
  </a>
  <img src="https://img.shields.io/badge/platform-Windows-2979FF?style=flat-square" alt="Windows">
  <img src="https://img.shields.io/badge/made%20with-C%2B%2B%20%2B%20SFML-FFCC00?style=flat-square" alt="C++ and SFML">
  <img src="https://img.shields.io/badge/license-MIT-00aa00?style=flat-square" alt="MIT License">
  <a href="https://github.com/L-Malakar">
    <img src="https://img.shields.io/badge/Dev-LMalakar-00aa00?style=flat-square" alt="Dev L-Malakar">
  </a>
  <br><br>
  <img src="https://yt3.ggpht.com/BLmMBYURFwjGhRRAIw5KT_aVGrt1YZEwQI-TMpdGmMbiuOucv5SCumKGoY1mko14K_aAV9LzdyE9GA=s240-c-fcrop64=1,20000000dfffffff-nd-v1-rwa" alt="Word-Man logo" width="255">
</div>

---
<table>
  <tr>
    <td><img src="https://yt3.ggpht.com/elyjG7UpLsRxA5GgqiF8P4ytdXqlqWW1G2a6p-oq9edKyjKZoZkMRD0X-2tPxPafGPLlJWigpY3PfYc=s640-c-fcrop64=1,38130000c7ecffff-rw-nd-v1" alt="Word-Man logo 2" width="100%"></td>
    <td><img src="https://yt3.ggpht.com/ax9sEo_AWQJbs5oThPINdXzaEwX5y5hzCxGS_8TEh_ixWsa77pCGm6b8YnrI_N0TPcZFrmGUCn-k=s640-c-fcrop64=1,38130000c7ecffff-rw-nd-v1" alt="Word-Man logo 1" width="100%"></td>
  </tr>
</table>

# Download (`Windows`)

<table>
  <tr>
    <td align="left"><b>Word-Man (v0.1.1)</b> full game (exe + DLLs + assets): (<code>Wordman_v0.1.1-windows-x64.zip</code>)</td>
    <td align="right"><a href="https://github.com/L-Malakar/Wordman/releases/download/0.1.1/Wordman_v0.1.1-windows-x64.zip">Download</a></td>
  </tr>
  <tr>
    <td align="left"><b>Word-Man (v0.1.1)</b> exe only (for updating an existing install — see the note below): (<code>Wordman_v0.1.1-startup.exe</code>)</td>
    <td align="right"><a href="https://github.com/L-Malakar/Wordman/releases/download/0.1.1/Wordman_v0.1.1-startup.exe">Download</a></td>
  </tr>
  <tr>
    <td align="left"><b>Source Code</b>: (<a href="https://github.com/L-Malakar/Wordman"><code>Wordman-main.zip</code></a>)</td>
    <td align="right"><a href="https://github.com/L-Malakar/Wordman/archive/refs/heads/main.zip">Download</a></td>
  </tr>
  <tr>
    <td align="left"><b>G++ Installation and Setup</b></td>
    <td align="right"><a href="https://github.com/sinhamajoni06-cell/Zero-Theory#g-installation-and-setup">Open link</a></td>
  </tr>
  <tr>
    <td align="left"><b>Development Warning</b></td>
    <td align="right"><a href="https://github.com/sinhamajoni06-cell/Zero-Theory#development-worning-">Open link</a></td>
  </tr>
</table>

> ⚠️ **The `startup.exe` alone will not run — it is only for updating an
> existing install** that already has the DLLs and the `main/` folder next to
> it. For a fresh install, download the full zip: it contains `Wordman.exe`,
> every runtime DLL and the whole `main/` data folder. Unzip it, open the
> `Wordman` folder and run `Wordman.exe` from **inside that folder** (not
> from inside the zip preview). If you run the bare `startup.exe` by itself,
> the game now explains exactly this in its error popup. Your saves (high
> scores, volume, fullscreen) are kept in `main/Data/User_data/`.

# Build from source (`Windows`)

Word-Man is written in **C++17 with SFML 3** and builds with **MSYS2 (UCRT64) + g++**:

1. Install [MSYS2](https://www.msys2.org/) at `C:\msys64`.
2. In the **UCRT64** shell run:
   ```
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml
   ```
3. From the repository root run **`build.bat`** — it compiles
   `Wordman\Wordman.exe`, embeds the exe icon, copies the assets, the word
   list and the runtime DLLs next to the exe, and offers to launch the game.
   (Set `SHOW_CONSOLE=1` at the top of the script to see error messages while
   debugging.)

CI does the same thing in the cloud: the
[Windows Build workflow](https://github.com/L-Malakar/Wordman/blob/main/.github/workflows/windows-build.yml)
builds the exe on every push, resolves **every runtime DLL** the game needs,
verifies the finished package file by file, and attaches the full zip to the
release when you push a version tag (for example `0.1.1`).

## Ghost AI
| Ghost  | Chase behavior                                   | Scatter corner |
|--------|--------------------------------------------------|----------------|
| Blinky | Targets Pac-Man's tile                           | Top right      |
| Pinky  | Targets 4 tiles ahead of Pac-Man                 | Top left       |
| Inky   | Mirrors Blinky around a point 2 tiles ahead      | Bottom right   |
| Clyde  | Chases when 8+ tiles away, otherwise retreats    | Bottom left    |

# File structure-
```
Wordman/
├── build.bat                      # build and launch script (builds Wordman.exe, copies assets and Data)
├── README.md / LICENSE / CHANGELOG.md
├── PRIVACY.md / CONTRIBUTING.md / CODE_OF_CONDUCT.md / SECURITY.md
├── .gitignore                     # ignores build output, saves and the local Gitmd/ folder
├── .github/
│   └── workflows/
│       └── windows-build.yml      # CI: builds the Windows exe and attaches it to releases
├── main/
│   ├── Data/
│   │   ├── word.txt                   # 50 words for Word Finding, 5 to 10 letters, sorted by length
│   │   └── User_data/                 # created by the game on first run (not committed)
│   │       ├── highscore.txt          # best score (Classic)
│   │       ├── highscore_word.txt     # best score (Word Finding)
│   │       ├── settings.txt           # fullscreen choice
│   │       └── sound_settings.txt     # volume and mute
│   └── assets/
│       ├── audio/
│       │   └── SFX/
│       │       ├── game_start.mp3     # intro jingle
│       │       ├── dot_1.mp3          # waka-waka (alternates with dot_2), also the reel tick
│       │       ├── dot_2.mp3
│       │       ├── siren_1.mp3        # background siren (faster as dots run out)
│       │       ├── siren_2.mp3
│       │       ├── siren_3.mp3        # (siren_4 / siren_5 are optional and skipped if missing)
│       │       ├── power_up.mp3       # loop while ghosts are blue
│       │       ├── eyes.mp3           # loop while eaten ghosts run home
│       │       ├── eat_ghost.mp3
│       │       ├── fruit.mp3          # also plays when the slot machine finds a word
│       │       ├── death.mp3
│       │       ├── extra_life.mp3     # also plays when the last letter is found
│       │       ├── pause.mp3
│       │       └── pause_beat.mp3
│       ├── TxT/
│       │   ├── PressStart2P-Regular.ttf   # arcade font (HUD, menus, loading text, collected letters)
│       │   └── name/
│       │       ├── crackman.ttf           # logo fonts: "WORD-MAN" title and the slot machine letters
│       │       ├── crackman front.ttf
│       │       └── crackman back.ttf
│       └── graphic/
│           └── game/
│               ├── logo.png               # window icon
│               ├── name.png               # WORD-MAN title image (README)
│               ├── app.ico                # exe icon (embedded by build.bat / CI)
│               ├── map.png                # walls only (not used by the code)
│               ├── Pac-man/
│               │   ├── Pac-Man (Up).gif
│               │   ├── Pac-Man (Down).gif
│               │   ├── Pac-Man (Left).gif
│               │   ├── Pac-Man (Right).gif
│               │   ├── Pac-Man (Death Animation).gif   # plays once when caught
│               │   ├── Pac-Man (Intermission #1).gif   # big Pac-Man in the intro and cutscene
│               │   └── Pac Man.png                     # life icon
│               ├── Blinky/                # red ghost
│               │   ├── Blinky (Up).gif
│               │   ├── Blinky (Down).gif
│               │   ├── Blinky (Left).gif
│               │   └── Blinky (Right).gif
│               ├── Pinky/                 # pink ghost
│               │   ├── Pinky (Up).gif
│               │   ├── Pinky (Down).gif
│               │   ├── Pinky (Left).gif
│               │   └── Pinky (Right).gif
│               ├── Inky/                  # cyan ghost
│               │   ├── Inky (Up).gif
│               │   ├── Inky (Down).gif
│               │   ├── Inky (Left).gif
│               │   └── Inky (Right).gif
│               ├── Clyde/                 # orange ghost
│               │   ├── Clyde (Up).gif
│               │   ├── Clyde (Down).gif
│               │   ├── Clyde (Left).gif
│               │   └── Clyde (Right).gif
│               ├── pickups/               # bonus fruit (SVG, drawn by nanosvg)
│               │   ├── cherry.svg
│               │   ├── strawberry.svg
│               │   ├── orange.svg
│               │   ├── apple.svg
│               │   ├── melon.svg
│               │   ├── galaxian.svg
│               │   ├── bell.svg
│               │   └── key.svg
│               └── map/
│                   ├── map_full_.png      # blue maze walls, no dots (drawing, hitbox and the white flash)
│                   ├── food.png           # small dots
│                   └── power_up.png       # 4 big power pellets
└── core/
    ├── lib/
    │   ├── header/
    │   │   ├── player.h             # Pac-Man movement, input, GIF animation, death animation
    │   │   ├── map.h                # map drawing, level-clear flash
    │   │   ├── map_box.h            # wall hitbox, lane movement, tunnel teleport
    │   │   ├── eat_system.h         # eating dots, power-up blinking, score, dots taken for letters
    │   │   ├── pickup_system.h      # bonus fruit and the level indicator
    │   │   ├── hud.h                # 1UP, score, HIGH SCORE, READY!, GAME OVER, life icons
    │   │   ├── title_screen.h       # home page: WORD-MAN logo, character list
    │   │   ├── loading_animation.h  # start-up chase scene, loading text and bar, cutscene
    │   │   ├── ui_panel.h           # menu screens: buttons, slider, volume popup, key navigation
    │   │   ├── menus.h              # title, mode select, slot, word win, pause, death, pass and info screens
    │   │   ├── slot_machine.h       # slot machine that picks the word (Crackman letters)
    │   │   ├── word_mode.h          # Word Finding: letters in the maze, word at the top, win check
    │   │   ├── audio_system.h       # global sound system (Audio::get()), saved sound settings
    │   │   ├── level_config.h       # difficulty per level (speeds, scared time, timing)
    │   │   ├── version.h            # version number for the INFO screen
    │   │   ├── stb_image.h          # GIF decoder (third-party, single header)
    │   │   ├── nanosvg.h            # SVG reader (third-party, single header)
    │   │   ├── nanosvgrast.h        # SVG rasterizer (third-party, single header)
    │   │   └── enemy/
    │   │       ├── gif_animation.h    # GIF loader (+ blue/white scared frames)
    │   │       ├── ghost.h            # ghost base class: tile movement, house, modes
    │   │       ├── blinky.h           # chases Pac-Man directly (speeds up near the end)
    │   │       ├── pinky.h            # aims 4 tiles ahead of Pac-Man
    │   │       ├── inky.h             # flanks using Blinky's position
    │   │       ├── clyde.h            # chases when far, retreats when close
    │   │       └── enemy_manager.h    # scatter/chase timing, scared mode, house release, collisions
    │   └── cpp/
    │       ├── game.cpp
    │       ├── player.cpp
    │       ├── map.cpp
    │       ├── map_box.cpp
    │       ├── eat_system.cpp
    │       ├── pickup_system.cpp
    │       ├── hud.cpp
    │       ├── title_screen.cpp
    │       ├── loading_animation.cpp
    │       ├── ui_panel.cpp
    │       ├── menus.cpp
    │       ├── slot_machine.cpp
    │       ├── word_mode.cpp
    │       ├── audio_system.cpp
    │       └── enemy/
    │           ├── gif_animation.cpp
    │           ├── ghost.cpp
    │           ├── blinky.cpp
    │           ├── pinky.cpp
    │           ├── inky.cpp
    │           ├── clyde.cpp
    │           └── enemy_manager.cpp
    └── src/
        └── engine/
            └── PacmanMain.cpp     # main(): game loop, states (Classic and Word Finding), input, error log, fullscreen
```

# License

The code of this project is licensed under the **MIT License** — see
[LICENSE](LICENSE). In short: you can use, copy, change and share it freely,
even in your own projects, as long as you keep the copyright notice.

Credits for third-party material, which keeps its own license:

- [PressStart2P](https://fonts.google.com/specimen/Press+Start+2P) font —
  SIL Open Font License (OFL).
- [`stb_image.h`](https://github.com/nothings/stb) — public domain.
- [`nanosvg.h` / `nanosvgrast.h`](https://github.com/memononen/nanosvg) —
  zlib license.

Game assets (GIFs, SVGs, sounds, the map) are part of this repository's
distribution. If you reuse them somewhere else, please credit Word-Man.

# Community & project files

- [CONTRIBUTING.md](CONTRIBUTING.md) — how to set up the project and send pull requests.
- [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) — the rules of this community.
- [SECURITY.md](SECURITY.md) — how to report a security problem privately.
- [PRIVACY.md](PRIVACY.md) — what the game stores on your computer (spoiler: it is fully offline).
- [CHANGELOG.md](CHANGELOG.md) — what changed in each version.
