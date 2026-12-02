# GOAT: a chess engine written in C

GOAT is a UCI chess engine written from scratch in C by **Envel Noyon** and **Thomas Taalbi** during their first year of engineering school (IN104 course, ENSTA Paris, 2026).

<p align="center">
  <img src="assets/demo.svg" alt="Animated replay of GOAT (depth 5) playing Stockfish 14.1 limited to 1350 Elo" width="456">
  <br>
  <em>A real game from the strength test below: GOAT (White) checkmates Stockfish 14.1 limited to 1350 Elo on move 18.</em>
</p>

## Features

- **Bitboard board representation**: one 64-bit integer per piece type, plus occupancy boards.
- **Attack masks**: precomputed for pawns, knights and kings. Attacks for bishops, rooks and queens are computed from the blocking pieces.
- **Full move generation**: captures, castling, en passant and promotions. Each move is checked for legality by playing it on a copy of the board. The generator was validated with **perft** on standard test positions.
- **Evaluation**: material plus piece-square tables.
- **Search**: negamax with **alpha-beta pruning** and **iterative deepening**.
- **UCI protocol**: the engine can be loaded into a chess GUI (Arena, Cute Chess, …) or driven from the terminal.

## Playing strength

GOAT plays at about **1340 Elo**. It scored 47.9 % in a 72-game match against Stockfish 14.1 limited to 1350 Elo.

| Opponent | Games | Wins | Draws | Losses | Score | Elo estimate |
|---|---|---|---|---|---|---|
| Stockfish 14.1, `UCI_Elo 1350` | 72 | 24 | 21 | 27 | 47.9 % | ≈ 1340 (95 % confidence interval: 1270 to 1400) |

How the match was played:

- GOAT searched to a fixed depth of 5 (`go depth 5`), which took 1.1 s per move on average.
- Stockfish played with 60 s + 0.6 s per game. Its strength was limited with `UCI_LimitStrength`.
- Each game started from one of 12 common openings (the first 6 half-moves were fixed). Each opening was played 3 times with each colour.
- A game was declared drawn on threefold repetition, the 50-move rule or insufficient material.

This rating uses the scale of Stockfish's `UCI_Elo` setting, which is anchored to the CCRL computer rating list. It is not a FIDE or Lichess rating.

## Terminal demo

Run the binary, then type UCI commands:

```text
uci
id name GOAT
id author NOYON TAALBI
uciok
position startpos moves e2e4 e7e5 g1f3

 8  ♖ ♘ ♗ ♕ ♔ ♗ ♘ ♖
 7  ♙ ♙ ♙ ♙ . ♙ ♙ ♙
 6  . . . . . . . .
 5  . . . . ♙ . . .
 4  . . . . ♟︎ . . .
 3  . . . . . ♞ . .
 2  ♟︎ ♟︎ ♟︎ ♟︎ . ♟︎ ♟︎ ♟︎
 1  ♜ ♞ ♝ ♛ ♚ ♝ . ♜

    a b c d e f g h

Trait aux    : noirs
En passant   : -
Roque        : KQkq
Evaluation   : -50

go depth 6
info score cp 0 depth 1 nodes 30 time 0
info score cp -130 depth 2 nodes 301 time 6
info score cp 115 depth 3 nodes 2517 time 9
info score cp -130 depth 4 nodes 25942 time 47
info score cp 115 depth 5 nodes 296485 time 458
info score cp -150 depth 6 nodes 3389697 time 6436
bestmove b8c6
```

The board is drawn for a dark terminal, so the filled symbols are White's pieces.

## Project layout

| Path | Contents |
|---|---|
| `src/bitboards.c` | Bitboard helpers (set/pop bits, least significant bit, printing) |
| `src/masques.c` | Attack masks for every piece |
| `src/echiquier.c` | Board state, FEN parsing, board display |
| `src/coups.c` | Move encoding, move generation and move execution |
| `src/perft.c` | Perft node counting, used to test the move generator |
| `src/eval.c` | Static evaluation (material and piece-square tables) |
| `src/negamax.c` | Negamax search with alpha-beta pruning |
| `src/uci.c` | UCI protocol loop |
| `src/main.c` | Entry point. Commented-out tests for each stage, then the UCI loop |
| `include/` | Header files |
| `fiches/` | Course worksheets 0 to 8 (in French), one per stage of the project |

## Original assignment: IN104 Project (2026), Programming a chess AI in C

- Hello
- This git repository is the skeleton from which you will program your chess engine in C, following worksheets 1 to 8.

- The ``src`` directory contains the project's source code. In the source files (``.c``) you will define some of the engine variables declared in the header files (``.h``) of the ``include`` directory, and implement the functions declared in those headers.

- You will test each feature as you implement it, using the entry point (the ``main()`` function) in ``main.c``.

- To compile your code, use the ``makefile``. Edit lines ``16`` and ``17`` so that the executables are named after you. You will also need to edit lines ``12`` and ``13`` of ``uci.h``.

- Before compiling, create the ``bin/`` and ``obj/`` directories at the root of the project, then the ``windows/`` and ``linux/`` directories inside ``obj/``.

- To compile, run the following from the root of the project: ``make DEBUG=1 && bin/NOYON_TAALBI_linux`` (you can leave out the DEBUG flag during testing to make the engine faster).

### Build prerequisites

- ``gcc``, which can be installed with ``sudo apt-get install gcc`` (on Ubuntu, for example).
- ``x86_64-w64-mingw32-gcc``, which can be installed with ``sudo apt-get install gcc-mingw-w64`` (on Ubuntu, for example).
