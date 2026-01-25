*This project has been created as part of the 42 curriculum by dbinti-m.*

## SO_LONG

## Descriptions

So_long is a small 2D game project using the MiniLibX graphics library. The player must collect all collectibles on the map and reach the exit using the shortest possible route. The game teaches basic game development concepts including window management, event handling, and sprite rendering.

Game features:
- Player movement with W/A/S/D keys
- Collectible items that must be gathered
- Exit that opens after collecting all items
- Move counter displayed in terminal
- Map validation using flood-fill algorithm

Map requirements:
- Must be rectangular and surrounded by walls (1)
- Must contain exactly one exit (E), one player start (P), and at least one collectible (C)
- Must have a valid path from player to all collectibles and exit

## Instructions

## Compilation

```
make
```

For bonus:
```
make bonus
```

## Execution

```
./so_long maps/map.ber
```

Example:
```
./so_long maps/map.ber
# Use W/A/S/D to move
# Collect all items (C) and reach the exit (E)
# Press ESC or click X to exit
```

## Map Format

Maps use `.ber` extension with the following characters:
- `1` - Wall
- `0` - Empty space
- `C` - Collectible
- `E` - Exit
- `P` - Player starting position

Example map:
```
1111111111111
10010000000C1
1000011111001
1P0011E000001
1111111111111
```

## Controls

- `W` - Move up
- `A` - Move left
- `S` - Move down
- `D` - Move right
- `ESC` - Exit game

## RESOURCES

- [MiniLibX Documentation](https://harm-smits.github.io/42docs/libs/minilibx)
- [42 Docs - so_long](https://harm-smits.github.io/42docs/projects/so_long)

## AI Usage

Used AI as a study buddy for understanding game loops, event handling, and graphics programming concepts
