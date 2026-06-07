*This project has been created as part of the 42 curriculum by ebin-ahm.*

# So Long

## Overview

**so_long** is a 2D top-down game built in C using MiniLibX, mimicking:

```bash
./so_long maps/test.ber
```

It uses:

- **Tile-based rendering** via MiniLibX XPM image blitting
- **Map parsing and validation** from a `.ber` file
- **Flood fill reachability check** to verify all collectibles and the exit are accessible
- **Keyboard input handling** for player movement
- **Move counter** printed to stdout on every step

---

## Usage

```bash
./so_long <map.ber>
```

Example:

```bash
./so_long maps/test.ber
```

The map file must have a `.ber` extension and follow the format described below.

---

## Map Format (`.ber`)

Maps are plain text files. Each character represents one tile:

| Character | Meaning       |
|-----------|---------------|
| `1`       | Wall          |
| `0`       | Empty floor   |
| `P`       | Player start  |
| `C`       | Collectible   |
| `E`       | Exit          |

**Rules enforced at startup:**

- The map must be rectangular
- The map must be fully enclosed by walls (`1`) on all four sides
- Exactly one `P` and one `E` required
- At least one `C` required
- All collectibles and the exit must be reachable from the player's start position

---

## 1. Map Parsing

`parse_map` (in `map_parser.c`) reads the `.ber` file using `get_next_line`, accumulates all lines into a single string via `ft_strjoin`, then splits it on `\n` using `ft_split` to produce the `char **map` array. Map dimensions are derived from the row count and the length of the first row. The player's starting coordinates are located and stored in the game struct.

---

## 2. Map Validation

`validate_map` (in `map_validator.c`) runs four checks in sequence:

1. **Rectangular** — every row must have the same length as `map[0]`
2. **Wall enclosure** — all cells on the top row, bottom row, left column, and right column must be `1`
3. **Valid characters** — only `0`, `1`, `P`, `E`, `C` are permitted
4. **Element counts** — exactly one `P`, one `E`, and at least one `C`; the collectible count is stored in the game struct

Any failure prints `Error\n` with a descriptive message to stderr and exits.

---

## 3. Flood Fill

`flood_fill` (in `flood_fill.c`) verifies that all collectibles and the exit are reachable from the player's starting position:

1. Copies the map into a separate `char **` allocation
2. Runs a recursive fill from `(player_x, player_y)`, marking visited tiles as `V` and stopping at walls
3. Scans the filled copy for any remaining `C` or `E` tiles
4. If any are found, the path is invalid — prints an error and exits

The original map is never modified during this check.

---

## 4. Rendering

`load_textures` (in `render.c`) loads five XPM files from the `textures/` directory into MiniLibX image structs at startup. `render_map` iterates over every tile in the map and blits the corresponding image to the window at position `(x * TILE_SIZE, y * TILE_SIZE)`. The render is called once at startup and again after every valid player move.

---

## 5. Movement

`move_player` (in `movement.c`) handles all player movement logic:

1. Computes the new position from `(player_x + dx, player_y + dy)`
2. Blocks movement into walls (`1`)
3. Blocks movement onto the exit (`E`) while any collectibles remain
4. If the new tile is `C`, decrements the collectible counter
5. If the new tile is `E` and the counter is zero, prints `You win!\n` and exits
6. Updates the map array and the player's stored coordinates
7. Increments and prints the move counter to stdout
8. Triggers a full re-render

---

## 6. Window and Input

`init_window` (in `init.c`) initialises MiniLibX, creates the window sized to `map_width × map_height × TILE_SIZE`, and registers two hooks:

- **Key hook** — WASD and arrow keys trigger `move_player`; ESC triggers cleanup and exit
- **Window close hook** — clicking the X button triggers cleanup and exit

---

## File Structure

| File | Description |
|------|-------------|
| `src/main.c` | Entry point — argument validation, extension check, pipeline orchestration |
| `src/map_parser.c` | File reading, `ft_split`-based map construction, player position lookup |
| `src/map_validator.c` | Rectangular, wall, character, and element count checks |
| `src/flood_fill.c` | Map copy, recursive fill, reachability verification |
| `src/render.c` | Texture loading and per-tile image blitting |
| `src/init.c` | MiniLibX init, window creation, key and close hooks |
| `src/movement.c` | Player movement, collectible pickup, win condition, move counter |
| `include/so_long.h` | Header — structs (`t_game`, `t_img`), defines, function prototypes |
| `utils/` | Re-implemented standard library functions (see Utils below) |
| `Makefile` | Build rules (`cc`, `-Wall -Wextra -Werror`), MiniLibX compilation |

---

## Utils

| File | Functions |
|------|-----------|
| `ft_strlen.c` | `ft_strlen` — returns the length of a string |
| `ft_strdup.c` | `ft_strdup` — allocates and returns a duplicate of a string |
| `ft_split.c` | `ft_split` — splits a string by a delimiter into a `char **` |
| `ft_strncmp.c` | `ft_strncmp` — compares two strings up to `n` characters |
| `ft_putstr_fd.c` | `ft_putstr_fd` — writes a string to a given file descriptor |
| `ft_itoa.c` | `ft_itoa` — converts an integer to a heap-allocated string |
| `ft_strjoin.c` | `ft_strjoin` — concatenates two strings into a new allocation |
| `get_next_line.c` | `get_next_line` — reads one line at a time from a file descriptor |
| `ft_memcpy.c` | `ft_memcpy` — copies `n` bytes from source to destination |
| `ft_memset.c` | `ft_memset` — fills `n` bytes of memory with a given value |

---

## Build

```bash
make        # compile
make clean  # remove object files
make fclean # remove object files and binary
make re     # full rebuild
```

> **Note:** MiniLibX (`minilibx-linux/`) must be present in the project root. Clone it with:
> ```bash
> git clone https://github.com/42Paris/minilibx-linux
> ```

---

## Controls

| Key          | Action     |
|--------------|------------|
| `W` / `↑`    | Move up    |
| `S` / `↓`    | Move down  |
| `A` / `←`    | Move left  |
| `D` / `→`    | Move right |
| `ESC`        | Quit       |
| Window close | Quit       |

---

## Testing

#### Basic run
```bash
./so_long maps/test.ber
```

#### Invalid map — no walls
```bash
./so_long maps/no_walls.ber
```

#### Invalid map — no collectibles
```bash
./so_long maps/no_collect.ber
```

#### Invalid map — bad characters
```bash
./so_long maps/bad_char.ber
```

#### Invalid map — general bad format
```bash
./so_long maps/bad.ber
```

#### Wrong argument count
```bash
./so_long
./so_long maps/test.ber extra_arg
```

#### Wrong extension
```bash
./so_long maps/test.txt
```

#### Valgrind leak check
```bash
valgrind --leak-check=full ./so_long maps/test.ber
```
