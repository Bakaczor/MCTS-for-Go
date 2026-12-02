# MCTS for Go

A console application for playing Go against a human or a computer opponent. The computer player uses a Monte Carlo Tree Search (MCTS) algorithm. The project includes CPU and GPU (CUDA) implementations of the random playout stage, with the CUDA implementation running playouts in parallel.

The project was built using C++20 and with CUDA Toolkit 12.2.

## How the computer player works

The computer player builds an MCTS tree while its move-time budget remains. Each search iteration selects a node, expands an unvisited legal move, runs a batch of random playouts, and propagates the resulting rewards back through the tree. The child-selection step uses a UCB-style score.

The number of playouts in each batch is controlled by `-S`. The GPU path is enabled by the `GPU` compile-time constant in `ComputerPlayer.cpp` (the CPU simulation path is present in the source but is not selected by the default).

## Requirements

- A C++20-compatible compiler.
- CUDA Toolkit 12.2.
- A CUDA-capable NVIDIA GPU when using the default GPU configuration.

## Running the application

```text
<executable> [-S <number>] [-T <seconds>]
```

| Option | Description | Default |
| --- | --- | ---: |
| `-S <number>` | Number of playouts for node in each MCTS simulation batch. | `5` |
| `-T <seconds>` | Maximum time allowed for the computer player to select a move. | `5` |

Both values must be positive integers.

After startup, the application asks for the following settings:

| Setting | Accepted values |
| --- | --- |
| Board size | `9`, `13`, or `19` |
| Handicap | `0` or `2` through `9` |
| Komi | `5.5` or `6.5` |
| Black player | `human` or `computer` |
| White player | `human` or `computer` |

With no handicap, black moves first. When a handicap is selected, white moves first.

## Playing a move

Enter a board coordinate using a column letter and row number (for example, `D4`). Enter `pass` to pass. The board is printed in the console after each accepted move.

## Rules and scoring

The implementation is based on the *Basic Go Rules*, with some exceptions. It uses Chinese-style area scoring rather than Japanese scoring. The reported score is calculated from black's perspective: a positive value favors black, while a negative value favors white. Komi is applied to white's score.

## Source overview

- `Goban.h` / `Goban.cpp` - board representation, move validation, captures, and scoring.
- `Player.h`, `HumanPlayer.h`, and `ComputerPlayer.h` - player interfaces and implementations.
- `State.h` / `State.cpp` - MCTS tree nodes and CPU/GPU simulation coordination.
- `device.cuh` / `device.cu` - device-side Go rules and board utilities.
- `kernel.cuh` / `kernel.cu` - CUDA kernel, per-thread playout execution, and result reduction.
- `Setup.h` / `Setup.cpp` - command-line options and interactive game configuration.
- `Utility.h` - board-index, coordinate, neighbour, and hash utilities.

## Contact
If you have any questions or suggestions feel free to contact me at ordinary.email.address@protonmail.com.

---
*Copyright © 2024 Bartosz Kaczorowski*