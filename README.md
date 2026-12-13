# Space Invaders

Space Invaders game for the PC lab at UTM, FCIM (final C project, team of 3).
Written in C11 with [raylib](https://www.raylib.com/) for the window, drawing and keyboard input.
All game rules (movement, bullets, enemy formation, waves) are our own code.

> This README is a draft and is filled in as the modules get merged.
> Sections marked TODO are waiting for the matching module.

## Platform

Tested on **macOS** (Apple Silicon) with CLion and from the terminal.

## Dependencies

- C compiler with C11 support (Apple clang from Xcode Command Line Tools)
- CMake 3.16 or newer
- raylib 5.x

Install on macOS with Homebrew:

```bash
xcode-select --install          # only if the compiler isn't installed yet
brew install cmake raylib
```

## Build and run

From the project root:

```bash
cmake -S . -B build
cmake --build build
./build/space_invaders
```

In CLion: open the project folder, wait for CMake to load, press **Run**.

## Controls

| Key | Action |
|---|---|
| Enter | start from the main menu |
| A / Left arrow | move left |
| D / Right arrow | move right |
| Space (hold) | shoot, limited by the cooldown |
| P | pause or resume |
| R | restart from pause, victory or defeat |
| F | toggle borderless fullscreen on any screen |
| Esc | quit |

## Project structure

| File | What it does |
|---|---|
| `src/types.h` | all shared structs, enums and constants |
| `src/bullets.c/.h` | heap bullet pool, used for player and enemy bullets |
| `src/player.c/.h` | player input, movement, shooting cooldown, blink |
| `src/formation.c/.h` | enemy grid, movement, edge descent, enemy fire, waves |
| `src/collisions.c/.h` | player and enemy hits, points, damage and temporary invulnerability |
| `src/game.c/.h` | session creation and cleanup, pause, wave transitions, victory and defeat |
| `src/hud.c/.h` | menu, playfield, HUD, pause and result screens |
| `src/main.c` | keyboard input, restart and game loop |

## Main data structures

**`Game`** holds the whole game state: screen, player, both bullet pools,
the formation, wave and score. It is allocated once per session with `calloc` and passed
by pointer everywhere. There are no global variables.

**`BulletPool`** is a fixed-capacity array of `Bullet` on the heap
(`calloc(capacity, sizeof(Bullet))`) with an explicit `capacity` and
`active_count`. Firing takes the first slot with `active == false`; removing a
bullet just sets `active = false`, so slots are reused and nothing is shifted.
If every slot is busy the shot is skipped. `pool_remove` ignores a slot that is
already free, so one bullet can never be counted twice.
Capacities: 8 player bullets, 16 enemy bullets.

**`Formation`** owns a heap array of `Enemy` (5 rows x 11 columns). It is
allocated at the start of every wave and freed before the next one.
`edge_latched` makes sure the formation drops only once per wall contact.

**`Player`** keeps position, speed, lives and two timers: `fire_timer` for the
shooting cooldown and `invuln_timer` for the blink after a hit.

## Difficulty limits

Per wave (wave 1 to 3), set in `types.h`:

| | Formula | Limit |
|---|---|---|
| Formation speed | 40 + 20 x (wave - 1) px/s | max 100 px/s |
| Enemy fire interval | 1.20 - 0.25 x (wave - 1) s | min 0.60 s |

## Test checklist

| Test | Result |
|---|---|
| Hold Space: shots come with a pause (0.35 s), never more than 8 bullets on screen | OK |
| Bullets that leave the screen free their slot and it gets reused | OK |
| Ship stops at the left and right walls | OK |
| Enemy hit costs one life and starts a 1.5 s timer | OK (logic test) |
| Formation reverses and drops once per wall contact | TODO |
| Enemies shoot only from the bottom-most alive enemy of a column | TODO |
| Several bullets near one enemy: one kill, points once | OK (logic test) |
| Several hits on the player close together: invulnerability holds | OK (logic test) |
| Clear a wave with bullets on screen: no leftovers | OK (logic test) |
| Last life lost or a living enemy reaches the player zone: simulation stops | OK (logic test) |
| Clear all 165 enemies across three waves, retain HP and win with 2970 points | OK (logic test) |
| Start with Enter and restart with R from pause, victory and defeat | OK (simulated input, 300 restarts) |
| Pause during invulnerability | OK (timers and positions frozen, resumed with P) |

## Memory check

Local macOS logic test with simulated input and drawing disabled, 300 restarts. AddressSanitizer reported no errors. The leaks tool reported zero leaked bytes with a restricted memory access warning. A full interactive run under leaks is still pending.

```bash
leaks --atExit -- ./build/space_invaders
```

## Known issues

- The next wave starts immediately, keeping HP and score. R starts a new game on wave one with three lives and zero points.

## Contributions

| Name | Modules / functions | Tests |
|---|---|---|
| Somis Roman (student 1) | `types.h`; `bullets.c` (`pool_create`, `pool_destroy`, `pool_fire`, `pool_update`, `pool_remove`, `pool_clear`, `bullet_rect`, `pool_draw`); `player.c` (`player_init`, `player_read_input`, `player_update`, `player_is_invulnerable`, `player_draw`) | cooldown, pool capacity and reuse, play-area bounds, blink |
| Max (student 2) | `formation.c` (`formation_start_wave`, `formation_destroy`, `formation_update`, `formation_draw`, `formation_kill`, `formation_cleared`, `enemy_points`) | TODO |
| Artiom (student 3) | `collisions.c` (`check_player_bullets`, `check_enemy_bullets`), score and HP display, `game_update`, `finish_wave`, `game_create`, `game_destroy`, `game_handle_keys`, `game_can_restart`, `hud_draw` | pause, restart, wave transitions, victory, both defeats, single kills, scoring, simultaneous hits, timer expiry and zero HP |
