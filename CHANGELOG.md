# Changelog

All notable changes to Word-Man are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.1.3] — 2026-12-17

Optimization release: the same game, 40% lighter. No gameplay or visual
quality changes — every asset was either re-encoded losslessly or verified
imperceptible, and every variant the code can build is now built in code.

### Changed

- **The assets are 40% smaller** (2.18 MB → 1.31 MB). What was done, and
  how it was verified:
  - **Fonts are subset to the ASCII glyphs the game renders** —
    PressStart2P 116 KB → 21 KB, the three Crackman faces 136 KB → 36 KB.
    The full fonts cover every other script; the game only ever draws
    A-Z, 0-9 and punctuation (checked by scanning every string literal).
  - **The sound effects are mono 64 kbps now** (279 KB → 160 KB). The
    arcade hardware was mono and these are arcade blips — each file's
    duration was verified unchanged after re-encoding.
  - **The three music loops re-encode to Vorbis quality 3, stereo kept**
    (1.45 MB → 0.96 MB) — transparent for chiptune content.
  - **The pellet, power-pellet and maze images are palette-packed
    pixel-exactly** (their sources use only 2-3 colors).
  - **logo.png is re-paletted to 256 colors** (64 KB → 6.7 KB). A pixel
    comparison against the original shows the worst channel difference is
    31/255 on a handful of anti-aliasing edge pixels and nothing above
    that — invisible at title-screen size.
- **One maze image, one decode.** `map.png` (walls only) shipped as a
  byte-identical copy of `map/map_full_.png`. The game now loads the one
  maze file once and derives both other variants in code: the walls-only
  texture (the dots masked out) and the white flash texture (wall pixels
  recolored). The decoded maze image is also shared by the renderer
  (`Map`) and the hitbox (`MapBox::buildFromImage`) instead of each
  reading the file separately.

### Removed

- **`graphic/game/map.png`** — the duplicate maze file. The walls-only
  texture it fed is now generated from `map/map_full_.png` at startup.

Deliberately not touched: the ghost GIFs (about 180 bytes each — their
frightened and flashing frames were already recolored in code), the four
Pac-Man direction GIFs (Up/Down are not pure rotations of Right, so
rotating one sprite in code would visibly change him), `name.png` (the
README banner, kept pristine) and `Pac Man.png` (its 174 alpha levels
would be destroyed by palette packing).

## [0.1.2] — 2026-12-14

Bug-fix release from a full pass over the C++ code, plus several new features.

### Fixed

- **Classic mode after a Word Finding game could never be cleared.** The
  "word mode requested" flag was never cleared when a game started, so the
  first Classic game after any Word Finding round silently ran as a broken
  Word Finding game — no letters on the maze, and the level could never
  finish because the win check looked at the wrong mode. The flag is now
  reset for every new game.
- **Pressing Enter on the mode-select screen ignored the highlighted
  button.** It always started Classic — even when WORD FINDING was
  highlighted, which started both flows at once. Enter now uses the
  highlighted button.
- **The slot machine could pick from an empty word pool** when the word
  list contained only duplicate copies of the previous word, which made the
  random picker read outside its range (undefined behavior / crash). The
  pool now keeps the previous word as a safe fallback instead.
- **The Word Finding penalty popup was dishonest.** Collecting a wrong
  letter with a score under 50 showed "-50" while the game actually took
  less. The popup now shows the real amount (and nothing is shown at a
  score of 0).
- **The ABOUT page never appeared.** The button existed, but the page was
  never built, so clicking ABOUT only dimmed the screen while every other
  button vanished. The page is now built at startup and renders like the
  INFO page; every link on it works.
- **RESET SCORES did not always reset what it said.** The wipe removed the
  two high-score files and zeroed the high-score counter, but the HUD's
  current score was left standing, and a later mode switch could reload a
  stale value when the file read came back empty. The reset now zeroes
  both HUD numbers instantly, and loading a missing file means "no high
  score" — a wipe is a wipe, every time.
- **The volume percentage sat on the SOUND button in the settings.** The
  slider drew its percent text right under the track, exactly where the
  next button starts. The text now sits beside the slider on its own
  row — in the settings and the pause menu alike.
- **The PAUSE and MUTE keys ignored the key binds.** Both keys were read
  from a hardcoded P and M instead of the player's bindings, so after
  rebinding them on the KEY BINDS screen the old keys kept working and
  the new ones did nothing. Both actions now go through the bindings
  (Esc is still reserved for menus and cannot be bound).

### Added

- **RESTART button in the pause menu.** Until now a mid-run restart meant
  pause → MENU → PLAY → choosing the mode again. The pause menu now has
  RESTART next to RESUME and MENU; mouse, keyboard and gamepad all work.
- **The window title shows the version** ("Word-Man v0.1.2"), in windowed
  mode and fullscreen.
- **ABOUT page on the title screen.** It opens from a small info icon
  beside the settings gear at the top of the screen, so the bottom row is
  back to PLAY / INFO / QUIT. The page shows SOURCE CODE, SOURCE ZIP (direct
  download of the source code), REPORT A BUG, NEW FEATURE and DEV PROFILE —
  each button opens the right GitHub page in the browser, BACK returns.
- **Auto-pause when the window loses focus.** Alt-Tab or clicking another
  window freezes the game exactly like a manual pause until the player
  resumes it.
- **Yes/No confirmation for destructive buttons.** RESET SCORES, RESTART,
  MENU (while a game is running), UNINSTALL and the window close button
  now open an "are you sure?" screen — CANCEL is highlighted first,
  Esc/gamepad-B cancels — so a stray click can no longer wipe the high
  scores or abandon a running game. After a game is already over, RESTART
  and MENU stay one-click, since nothing is lost.
- **UNINSTALL in the settings screen — but only when it makes sense.** If
  the game was set up with the installer, its uninstaller
  (`unins000.exe`) sits next to the exe, and settings shows an UNINSTALL
  button. A warning screen comes first (the game folder will be deleted
  and there is no way back; only the saves in `User_data` are kept),
  then the Yes/No question, and on YES the standard Windows uninstaller
  starts while the game closes. Portable zip copies show nothing.
- **KEY BINDS screen — in the settings and on the LEVEL CLEAR screen.**
  SETTINGS now has a KEY BINDS button that opens a rebind menu like any
  other game: ten actions (the four steering keys and their WASD
  alternates, PAUSE and MUTE) each show their current key — click one,
  press a key, done. A key can serve only one action: picking a key that
  is already in use is refused with a red note. Every customized action
  carries a small reset arrow that puts just that key back, RESET
  DEFAULTS asks Yes/No before restoring arrows / WASD / P / M at once,
  and the LEVEL CLEAR menu got the same KEY BINDS button so the keys can
  also be changed mid-game. The choices are saved to
  `main/Data/User_data/keys.txt` so they survive a restart; the steering
  follows the bindings in game, Esc stays reserved for the menus (it
  cannot be bound), and fullscreen stays on F11 / Alt+Enter.
- **Icons on the menu buttons.** Every text button now carries a small
  pixel-art glyph in the same style as the settings gear — play triangles
  on PLAY / RESUME / NEXT, the exit symbol on QUIT, an arrow on BACK, a
  house on MENU, a speaker on the sound toggle, corners on FULLSCREEN, a
  circular arrow on RESTART / RESET SCORES, a letter A on WORD FINDING,
  angle brackets / download / bug / plus / person on the ABOUT links, a
  trash bin on UNINSTALL, and a check or cross on the Yes/No screen.
  Buttons got a few pixels wider so text and icon never collide.
- **Background music.** The menus used to be quiet — now the title screen
  (and everything on it), the Word Finding slot machine and the LEVEL
  CLEAR screen each loop their own chiptune track, while actual gameplay
  keeps the arcade sirens. The three tracks are CC0 (public domain) works
  from OpenGameArt — by Joth, SubspaceAudio (Juhani Junkala) and Wolfgang_
  — credited with their source links in `main/assets/audio/Music/CREDITS.txt`.
  They were re-encoded to OGG Vorbis with the silence trimmed so they loop
  tightly, play at 60% of the sound volume so the effects stay on top, and
  the game runs fine when the folder is missing.
- **UI sound effects.** Until now only the arcade events made noise — every
  menu was silent, a button press gave no feedback at all. Every button
  now answers with a short click; BACK / CANCEL, and Esc or gamepad-B
  closing a screen, play a falling tone; YES on a confirmation chimes;
  and a refusal buzzes: a rebind key that is already in use, a wrong
  letter in Word Finding, PLAY WORD while the reels still spin. Moving
  the menu highlight and each volume step (keys, gamepad, mouse wheel)
  tick quietly, F11 / Alt+Enter answers like the FULLSCREEN button, a
  captured rebind key clicks home, and canceling a rebind falls back.
  The five sounds are tiny generated WAVs
  (`main/assets/audio/SFX/ui_*.wav`) and follow the same volume and mute
  settings as the game itself.

### Changed

- **The big DOWNLOAD button on the README now points at the installer**
  (`Wordman_v0.1.2-setup.exe`) instead of the zip; the zip stays in the
  download table below.
- **Contributor forms.** The repository ships Bug report and Feature
  request issue templates plus a contact config, and CONTRIBUTING.md links
  them — anyone can report a bug or suggest a feature cleanly without
  knowing the project's conventions.
- **Only the current release note is kept in the repository** (`Gitmd/`).
  Older notes live in their GitHub Releases, where people actually
  download them.
- **No volume bar on the settings screen.** Scrolling the wheel or pressing
  the volume keys there now just moves the slider that is already on
  screen, instead of also flashing the HUD volume indicator — the same
  behavior as the pause menu. While a Yes/No confirm is open, Esc only
  cancels the dialog; it no longer also unpauses the game.
- **The ghost AI now plays by the original arcade rules.** The four
  personalities (Blinky chases your tile, Pinky aims four tiles ahead,
  Inky doubles the vector through Blinky, Clyde chickens out within eight
  tiles), the scatter/chase schedule, house exit counters and frightened
  randomness already matched the arcade — but Cruise Elroy, Blinky's
  end-game speed-up, did not: from level 5 he ran at up to 105% of full
  speed while Pac-Man tops out at 100%, and he kept that speed
  immediately after you lost a life, which made late levels effectively
  unwinnable. He now tops out at 100% — matching you, never passing you —
  drops back to ghost speed at level 21+ (where even Pac-Man slows down),
  and is on hold right after a death until you eat the first dot, exactly
  like the original. The Elroy dot thresholds now follow the arcade table
  as well (50/60/60/60 for levels 9-12, not 60/60/60/80).

## [0.1.1] — 2026-12-14

Fix release for the first CI-built Windows package.

### Fixed

- **The game no longer starts with files missing.** The CI package now ships
  every runtime DLL: after the build, the workflow walks the full dependency
  chain of the exe (with `ldd`) and copies each required DLL from MSYS2 —
  SFML, OpenAL, freetype and their own dependencies (libpng, zlib, brotli,
  …) — until nothing is left, and it fails the build if a core DLL is
  missing.
- **The package now has the folder layout the exe expects.** The 0.1.0 zip
  copied the assets one level too high (`Wordman/assets/…` instead of
  `Wordman/main/assets/…`), so even the full zip started with the error popup
  listing many missing files. The exe loads `main/…` relative to its own
  folder, so CI now copies the whole `main/` tree next to `Wordman.exe`,
  checks the copied files immediately, and verifies the extracted zip against
  the exact paths the game loads (word list, fonts, graphics, SFX, GIFs).
- **The error popup now lists every missing file by name.** The game used to
  stop at the first failed texture (for example only `map.png`), hiding the
  rest of the story. A new preflight pass runs before loading and checks all
  51 game files — the word list, all fonts, the map graphics, every pickup
  SVG, every ghost and Pac-Man animation, every sound — and prints each
  missing one into `error.log` and the error popup, so the report says
  exactly what is absent and from where.
- **Incomplete packages can no longer be published.** The workflow extracts
  the finished zip inside CI and verifies the exe, every DLL, the word list,
  the fonts, all ghost folders, all 8 fruit SVGs, the map graphics, the SFX
  set and the GIF animations — and now also compares every file under
  `main/` in the zip against the repository, file by file, so no asset can
  be silently lost in packaging.
- Download links in the README and the release notes now use the real
  release tag format (`0.1.0`, `0.1.1` — without a `v` prefix), matching the
  tags created on GitHub.
- Fixed the CI sanity check itself: it searched for `sfml-graphics*.dll`,
  but MSYS2 names the SFML libraries `libsfml-*-3.dll` (with the `lib`
  prefix). The check failed right after all DLLs had been collected
  correctly; it now greps the bundled list for the real names, including the
  recursive dependencies the collection added (libpng, zlib, brotli,
  harfbuzz, mbedtls, …).
- Renamed two ghost animations whose file names had a typo:
  `Blinky (RIght).gif` and `Inky (RIght).gif` are now `… (Right).gif`,
  matching what the code loads. The game only ever found them because
  Windows ignores letter case; on case-sensitive systems they counted as
  missing.
- **The game finds its files no matter how it is started.** Windows starts an
  exe in whatever folder it was launched from — a shortcut's "Start in" field
  or a terminal can point somewhere else, and then the game sees no assets
  at all. The game now switches to its own exe folder on start, so assets,
  saves and `error.log` are always found next to it. If the data folder is
  still genuinely absent, the error popup says exactly that (and how to fix
  it) before listing the missing files.

### Changed

- The release zip now extracts into a `Wordman/` folder: unzip it, open the
  folder and run `Wordman.exe`.
- **A real Windows installer now ships with the release.** CI compiles
  `Wordman_v0.1.1-setup.exe` with Inno Setup from the exact files that go
  into the zip. It is a standard wizard: license page, install-folder
  choice, a desktop-shortcut checkbox and "launch Word-Man" on the finish
  page. Word-Man appears in "Apps & features" with a proper uninstaller;
  files the game creates later (saves in `main\Data\User_data\`) are not
  touched by uninstalling. The portable zip stays exactly as it was, and
  the bare startup exe is replaced by the installer.

## [0.1.0] — 2026-12-13

First release of this repository: Word-Man, the Pac-Man game with a mix of
word-finding, made with C++17 and SFML 3.

### Added

- **Classic mode** — the full maze: dots, power pellets, fruit bonuses,
  scatter/chase ghost AI (Blinky, Pinky, Inky, Clyde), siren speed-up,
  level progression and the level-clear flash.
- **Word Finding mode** — eating dots reveals letters; the slot machine picks
  the target word from `main/Data/word.txt`; find every letter to win the word.
- **Ghost AI per personality** — Blinky chases directly (speeds up near the
  end), Pinky aims 4 tiles ahead, Inky flanks using Blinky's position, Clyde
  chases when far and retreats when close.
- **Fruit pickups** — cherry, strawberry, orange, apple, melon, galaxian, bell
  and key (SVG, rasterized with nanosvg), with a level fruit indicator.
- **Title screen, menus and HUD** — WORD-MAN logo, character list, mode
  select, pause, death, win and info screens; 1UP/HIGH SCORE, READY! and
  GAME OVER, life icons.
- **Settings** — volume popup with slider, mute, and fullscreen choice; saved
  between sessions in `main/Data/User_data/`.
- **High scores** — kept per mode, resettable from the menu.
- **Quality-of-life** — resizable window with letterboxed 800×600 view,
  window icon, embedded exe icon, hidden console with a popup when the game
  stops due to an error, and a crash log in `error.log`.
- **Build tooling** — `build.bat` for MSYS2 UCRT64 (g++, icon embedding, asset
  sync, DLL copy) and a GitHub Actions workflow that builds Windows releases
  automatically.

### Notes

- The version counter restarts at 0.1.0 with this repository; it is unrelated
  to earlier builds of the project.
- The code is licensed under the MIT License; third-party assets keep their
  own licenses (see README → License).

[0.1.1]: https://github.com/L-Malakar/Wordman/releases/tag/0.1.1
[0.1.0]: https://github.com/L-Malakar/Wordman/releases/tag/0.1.0
