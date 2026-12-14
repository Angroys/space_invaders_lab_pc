# Space Invaders

Space Invaders game for the PC lab at UTM, FCIM (final C project, team of 3).
Written in C11 with [raylib](https://www.raylib.com/) for the window, drawing and keyboard input.
All game rules (movement, bullets, enemy formation, waves) are our own code.

## Platform

Tested on **macOS** (Apple Silicon) with CLion and from the terminal.

## Dependencies

- C compiler with C11 support (Apple clang from Xcode Command Line Tools)
- CMake 3.16 or newer
- raylib (tested with Homebrew 6.2)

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
| Remove both outer columns and check turns at both walls | OK (surviving edges, one drop per contact) |
| Enemies shoot only from the bottom-most living enemy in a nonempty column | OK (500 shots with empty columns and a gap in the bottom row) |
| Several bullets near one enemy: one kill, points once | OK (logic test) |
| Several hits on the player close together: invulnerability holds | OK (logic test) |
| Clear a wave with bullets on screen: no leftovers | OK (logic test) |
| Last life lost or a living enemy reaches the player zone: simulation stops | OK (logic test) |
| Clear all 165 enemies across three waves, retain HP and win with 2970 points | OK (logic test) |
| Start with Enter and restart with R from pause, victory and defeat | OK (simulated input, 300 restarts) |
| Pause during invulnerability | OK (timers and positions frozen, resumed with P) |
| F switches to fullscreen and back while paused | OK (800 x 600 to 1920 x 1080 and back) |

## Memory check

Local checks on Apple Silicon with Apple Clang 21 and raylib 6.2 used temporary test harnesses. No test shortcuts are enabled in the game.

- A scripted raylib run rendered all three waves, victory, both losses, pause, fullscreen and restarts. The harness placed shots on enemies to exercise the normal collision and wave code. macOS `leaks` reported **0 leaks, 0 leaked bytes**, with a warning about restricted memory access.
- AddressSanitizer and UndefinedBehaviorSanitizer reported no errors in the logic tests, including 300 restarts.
- A separate check counted game allocations and frees across 300 three-wave sessions and simulated five allocation failures. Each cleanup left zero outstanding game allocations.

To reproduce the memory check manually, run the command below, play through the waves, restart with R, then exit with Esc.

```bash
leaks --atExit -- ./build/space_invaders
```

## Known issues

- No blocking gameplay issues found in the checks above. Fullscreen preserves the 4:3 playfield, so wider displays have side margins.

## Contributions

| Name | Modules / functions | Tests |
|---|---|---|
| Somis Roman (student 1) | `types.h`; `bullets.c` (`pool_create`, `pool_destroy`, `pool_fire`, `pool_update`, `pool_remove`, `pool_clear`, `bullet_rect`, `pool_draw`); `player.c` (`player_init`, `player_read_input`, `player_update`, `player_is_invulnerable`, `player_draw`) | cooldown, pool capacity and reuse, play-area bounds, blink |
| Max (student 2) | `formation.c` (`formation_start_wave`, `formation_destroy`, `formation_update`, `formation_draw`, `formation_kill`, `formation_cleared`, `enemy_points`) | wall reverse and drop, bottom-row shooter pick, wave allocation and free, difficulty scaling per wave |
| Artiom Cuciuc (student 3) | `collisions.c` (`check_player_bullets`, `check_enemy_bullets`), score and HP display, `game_update`, `finish_wave`, `game_create`, `game_destroy`, `game_handle_keys`, `game_can_restart`, `hud_draw`, fullscreen | fullscreen, pause, restart, wave transitions, victory, both defeats, single kills, scoring, simultaneous hits, timer expiry and zero HP |
