# Console Snake in C++

A terminal Snake game with timed movement, randomly placed food, scoring, and increasing speed.

## Build and play

Use an interactive macOS or Linux terminal with Make and a C++17 compiler. Build and launch the game from the project directory.

```sh
make run
```

The snake starts moving right. Use **W**, **A**, **S**, and **D** to steer, and **Q** or **Ctrl+C** to quit. `@` marks the head, `o` marks the body, and `*` marks food. Each food adds one point and one segment. Hitting a wall or the body ends the game. Filling the board wins.

## Test

```sh
make test
```

The tests cover normal movement, turn handling, wall and self-collisions, food placement, growth, scoring, speed, a full board, and moving into the tail cell as it becomes free.

## Implementation

- `Snake` stores grid coordinates in a `std::deque`. It adds the new head with `push_front` and removes the tail with `pop_back` in constant time. A growth move keeps the old tail.
- `Board` keeps an occupancy grid for constant-time collision lookups. When placing food, it scans the grid and chooses uniformly from the empty cells.
- `Game` holds the current direction, pending turn, food, score, and game status. Each tick checks the next head position, updates the snake and occupancy grid, and shortens the move interval as the score increases. It starts at 180 milliseconds and stops speeding up at 65 milliseconds.
- `Terminal` uses `termios` and `poll` to read keys without waiting for Enter. The main loop uses `std::chrono::steady_clock` to schedule ticks and redraws the board after each tick.
