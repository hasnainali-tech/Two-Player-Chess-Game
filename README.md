# Two-Player Chess Game

A two-player chess game written in simple C++11 for the 3rd-semester Data
Structures project. The game runs in a Raylib desktop window. There is no
console interface; everything is done with the mouse and the side panel.

## Requirements

- Windows 10/11
- MinGW-w64 g++ with C++11 support
- Raylib 5.x (headers and `libraylib.a`)

On the lab machine Raylib is installed with the MinGW toolchain:

```
C:\winlibs-mingw64\mingw64\include\raylib.h
C:\winlibs-mingw64\mingw64\lib\libraylib.a
```

`build.bat` uses that path by default. If Raylib is installed elsewhere, set
`RAYLIB_DIR` before building:

```bat
set RAYLIB_DIR=C:\raylib\raylib
build.bat
```

## Build

### Option 1: build.bat (recommended)

```bat
build.bat
```

This produces `chess.exe` in the project folder. It links against
`-lraylib -lopengl32 -lgdi32 -lwinmm` and the MinGW runtime is linked
statically (`-static`), so no extra DLLs are needed next to the executable.

### Option 2: CMake

```bat
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

CMake creates `build\chess.exe` and copies `assets\` next to it. Pass
`-DRAYLIB_DIR=C:/path/to/raylib` if Raylib is not in the default location.

## Run

```bat
chess.exe
```

Keep the `assets` folder next to the executable. The GUI looks for
`assets/pieces/*.png` beside the executable, one level above it, and in the
current working directory, so running from the project folder also works.

## Controls

| Action | How |
| --- | --- |
| Select a piece | Left-click your piece. The square is highlighted and every legal destination is marked with a dot (a ring means a capture). |
| Make a move | Left-click a highlighted destination. |
| Cancel selection | Right-click, or click the selected piece again. |
| Promotion | Choose Queen, Rook, Bishop, or Knight in the pop-up. Escape or right-click cancels the move. |
| Undo | Click **Undo Move** (available while the game is running and a move exists). |
| Restart | Click **Restart Game**. This resets the board, turn, move history, and undo stack. |
| Score history | Click **Scores** to see the `ScoreBST` inorder records and the sorted leaderboard. Bubble, Insertion, and Selection buttons re-sort the leaderboard using the hand-written `Sorting` class. |
| N-Queens puzzle | Click **Puzzle** to run the recursive/backtracking `ChessPuzzle` solver for N = 4..8. |
| Knight graph BFS | Click **Graph** to open the knight-move graph. The overlay shows the start square, its adjacency list, and the BFS visit order. Click any square on the miniature board to run BFS from that square. |
| Exit | Click **Exit Game**, or close the window. |

The side panel shows the current turn, both players and their scores, check or
checkmate messages, the last few moves from the linked-list history, repetition
count, castling rights, and the halfmove clock.

## Implemented Chess Rules

- Standard initial setup and alternating turns.
- All six piece movement rules, captures, and path blocking.
- Knights jump over pieces.
- Pawn single/double moves, diagonal captures, en passant, and promotion
  (Q, R, B, N).
- Check detection; a player may not leave their own king in check.
- Checkmate and stalemate detection.
- Castling, including king/rook movement history, empty-path, check, and
  attacked-transit restrictions.
- Threefold repetition (automatic in this project), fifty-move draw, and
  insufficient-material draw.

## Data Structures Used

- **2D array**: `ChessBoard` stores the 8x8 board.
- **Singly linked list**: `MoveHistory` stores every completed move.
- **Linked stack**: `UndoStack` stores complete `Move` records for undo.
- **Binary search tree**: `ScoreBST` stores per-game score records and
  displays them in ascending order with an inorder traversal.
- **Sorting**: `Sorting` implements bubble, insertion, and selection sort for
  the aggregated leaderboard. `std::sort` is not used.
- **Hash table**: `HashTable` uses a simple polynomial hash, separate
  chaining, and dynamic rehashing to count repeated board positions.
- **Recursion/backtracking**: `ChessPuzzle` implements the N-Queens puzzle.
- **Graph + BFS**: `KnightGraph` stores all 64 squares as vertices and every
  legal knight move as an edge. The adjacency list is a fixed
  `int adjacency[64][8]` plus `int degree[64]`. BFS uses a custom array-based
  `KnightQueue` and a `bool visited[64]` array; no STL queue or vector is used.

## Knight Move Graph (BFS)

The **Graph** button opens a self-contained DSA demonstration. It does not use
or change the normal chess movement rules.

- There are 64 vertices, one per square. `vertex = row * 8 + col`, with row 0
  being rank 8 and column 0 being the a-file, so a1 is vertex 56 and h8 is
  vertex 7.
- An edge connects two squares when a knight can move between them. The eight
  L-shaped offsets are checked for every square; destinations outside the board
  are ignored.
- The adjacency list is `adjacency[64][8]` with `degree[64]`. A corner has
  degree 2, while a central square has degree 8.
- BFS marks the start visited, enqueues it, then repeatedly dequeues a vertex,
  records it, and enqueues each unvisited neighbour. The overlay numbers every
  square with its BFS visit order.
- The graph has V = 64 vertices and E = 168 undirected edges (336 directed
  adjacency entries). BFS runs in O(V + E) time and O(V) space.

## Project Files

| File | Role |
| --- | --- |
| `main.cpp` | Starts the GUI. |
| `Game.h` / `Game.cpp` | Game rules, turn handling, check/checkmate, scoring, and the GUI-facing API. |
| `ChessBoard.h` / `ChessBoard.cpp` | The 8x8 board, piece ownership, attacks, castling rights, and position keys. |
| `Piece.h` / `Piece.cpp` | Base `Piece` class and the `createPiece` factory. |
| `King`, `Queen`, `Rook`, `Bishop`, `Knight`, `Pawn` | One small class per piece type, using inheritance and virtual functions. |
| `Move.h` / `Move.cpp` | One move and enough information to undo it. |
| `MoveHistory.h` / `MoveHistory.cpp` | Singly linked list of moves. |
| `UndoStack.h` / `UndoStack.cpp` | Linked stack used by undo. |
| `ScoreBST.h` / `ScoreBST.cpp` | Binary search tree of score records. |
| `Sorting.h` / `Sorting.cpp` | Bubble, insertion, and selection sort. |
| `HashTable.h` / `HashTable.cpp` | Hash table for repeated positions. |
| `ChessPuzzle.h` / `ChessPuzzle.cpp` | Recursive N-Queens solver. |
| `KnightGraph.h` / `KnightGraph.cpp` | Knight-move graph, array-based adjacency list, custom queue, and BFS. |
| `ChessGUI.h` / `ChessGUI.cpp` | Raylib window, board and panel drawing, mouse input, promotion chooser, Scores, Puzzle, and Knight Graph overlays. |
| `build.bat` | Builds `chess.exe`. |
| `CMakeLists.txt` | CMake build for the graphical target. |

## Piece Images

The piece PNGs in `assets/pieces` are the standard Cburnett chess pieces,
downloaded from the chessboardjs project's piece set (originally from
Wikimedia Commons). They are licensed under CC BY-SA 3.0. See
`assets/pieces/README.txt` for the source and attribution.

## Notes / Limitations

- This is a local two-player game: no AI, networking, or database is used.
- Threefold repetition and the fifty-move rule are treated as automatic
  draws rather than claim-based draws.
- Move notation uses an unambiguous from-to format (for example `Ng1-f3`,
  `e5xd6 e.p.`, `e7-e8=Q`) rather than full SAN disambiguation.
