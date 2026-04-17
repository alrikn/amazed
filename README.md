# amazed

`amazed` is a C program that reads a maze/graph description from **stdin**, finds a path from `##start` to `##end` with **Breadth-First Search (BFS)**, and prints robot moves along that path.

## Features

- Parses the classic ant-farm style input format
- Supports comments (`#...`) and special markers (`##start`, `##end`)
- Builds an undirected graph from room links
- Finds one shortest path (in number of edges) with BFS
- Prints a turn-by-turn movement schedule for all robots

## Build

From the repository root:

```bash
make
```

This produces the binary:

- `./amazed`

Useful make targets:

- `make` – build
- `make clean` – remove object/coverage files
- `make fclean` – remove objects + binary + static library
- `make re` – full rebuild

## Run

```bash
./amazed < input_file
```

Example with the sample file in this repository:

```bash
./amazed < alrik_input.txt
```

You can also generate a random map with the included script:

```bash
./laby_gen.pl <size> <density_percent> <num_robots> > generated_map.txt
./amazed < generated_map.txt
```

- `size`: number of rooms
- `density_percent`: integer from `0` to `100`; each ordered room pair is linked when `density_percent > rand(100)`, so higher values produce denser mazes
- `num_robots`: number of robots to route (`laby_gen.pl` names this argument `nb_of_robots`)

## Input format

Expected structure:

1. Number of robots (positive integer)
2. Room definitions: `<name> <x> <y>`
3. One `##start` marker before the start room
4. One `##end` marker before the end room
5. Link definitions: `<roomA>-<roomB>`

Notes:

- Lines beginning with `#` are treated as comments (except `##start` / `##end`).
- Links are undirected.
- Room names used in links must exist.

Minimal example:

```text
3
##start
A 0 0
B 1 0
##end
C 2 0
A-B
B-C
```

## Output format

The program echoes normalized sections and then prints moves:

- `#number_of_robots`
- `#rooms`
- `#tunnels`
- `#moves`

Move lines use the format:

```text
P<robot_id>-<room_name>
```

Example:

```text
#moves
P1-B
P2-B P1-C
P3-B P2-C
P3-C
```

If no path is found, the program reports an error and exits with code `84`.

## How it works (high level)

1. **Parsing**
   - Reads stdin line by line.
   - Extracts robot count, rooms, start/end markers, and links.
2. **Graph construction**
   - Stores rooms in an indexed array.
   - Builds an adjacency matrix for links.
3. **Pathfinding (BFS)**
   - Runs BFS from start index.
   - Tracks each node’s parent to reconstruct the found path.
4. **Path reconstruction**
   - Walks backward from end to start using the parent array.
5. **Move scheduling**
   - Prints a staggered sequence so robots enter the path over turns.
   - Emits one line per turn under `#moves`.

## Exit codes

- `0` on success
- `84` on invalid input or unsolved maze
