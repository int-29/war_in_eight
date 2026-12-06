# War In Eight

A C++ game developed using the WinBGIm graphics library as part of the Introduction To Programming Course.

## Game Presentation

The game “War in 8” is a strategic game suitable for all ages. It requires attention and a keen eye for detail,
encourages the combinatorial analysis of possible moves, and fosters the habit
of seeing things through to the end. The game offers enthusiasts a wide scope for
study and analysis—not exactly simple—as it is perfectly suited for composing and solving problems, as well as for playing by correspondence.

## Gameplay

### Starting The Game

Two people play the game, each aiming to take the opposing
“army” out of the game. The game can end with the victory of one of the
players or in a draw. Playing the game requires an
8×8-square board (chessboard) and 8 pieces (pawns) for each
player—pieces that are of different colors. Let’s call the two players:
A and B, and the pieces—and their respective colors—white and black.
Initially, the pieces are arranged on the board as shown in Figure
1.0. It is important that both armies be placed on the same type of
squares—black or white.

<img src="images/Figure1.png" alt="Figure1.0" style="width:200px;"/>

### During The Game

During the game, through alternating moves, the white and black “soldiers”
attempt to encircle the opposing soldiers. A piece may only be moved to an adjacent, unoccupied square on the diagonal. It may be moved in any direction and orientation, but only diagonally.
For example, in the position shown in Figure 1.2, the white piece on a5 can
be moved to b4 or b6; the piece on e3 can be moved to b2, b4, or d2;
the piece on d4 can only be moved to d3, and so on.

<img src="images/Figure2.png" alt="Figure2.0" style="width:200px;"/>

When it is a player’s turn to make a move, the player may
do so with any of their own pieces (and only those), moving it one space. The basic rule of the “battle” states that any piece or pieces that, after a move has been made, become trapped (surrounded by other pieces, whether their own or their opponent’s),
and can no longer be moved, will be removed from the board without
the right to re-enter the battle. Therefore, after determining which player makes the first move, through alternating moves, the two
players will seek to trap—“take prisoner”—as many
opposing pieces as possible, in order to eliminate them from the game. A piece can be trapped by
1, 2, or 4 other pieces, depending on its position on the board.

After each move, either player has the right to remove
the opponent’s blocked piece or pieces from the board. If neither
player notices the pieces blocked by that move, or
“chooses not to notice” their own blocked pieces, the game continues without
revisiting the moves. Of course, on the next move, pieces that
remain trapped from one of the previous moves may also be removed
from the board.

### Winning Condition

The winner is the player who manages to take out more opposing soldiers,
that is, the one who has more pieces left on the board.

# How to run

1. Navigate to the **_Release_** folder of this repository.
2. Download the whole **_Release_** folder.
3. Run **_war_in_eight.exe_** to start the game.

# How to build

### Prerequisites

Before building the project, make sure you have installed:

- **_Microsoft Visual Studio 2010_**.
- [**_WinBGIm Graphics Library_**](https://home.cs.colorado.edu/~main/bgi/visual/).

### Build Instructions

1. Open **Microsoft Visual Studio 2010**.
2. Select **File** → **Open** → **Project/Solution**.
3. Navigate to the directory where you installed the **WinBGIm Graphics Library**.
4. Select and open **bgi.sln**.
5. In **Solution Explorer**, locate **Source Files** and open **main.cxx**.
6. Replace its contents with the contents of **main.cpp** from this repository.
7. Press **F5** to build and run the project.

### Game Screenshots

- Main Menu
  <img src="images/MainMenu.png" alt="Main Menu"/>

- Game Modes
  <img src="images/GameModes.png" alt="Game Modes"/>

- Choose Names
  <img src="images/ChooseNames.png" alt="Choose Names"/>

- Game Play
  <img src="images/GamePlay.png" alt="Game Play"/>

- Game Settings
  <img src="images/GameSettings.png" alt="Game Settings"/>

- Help
  <img src="images/Help.png" alt="Help"/>
