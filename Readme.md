# Console Tetris Game

A simple **Tetris clone** built in C++ that runs directly in the Windows console.  
The game uses a **console screen buffer** for rendering and includes rotation, collision detection, scoring, and increasing speed as you progress.

## Features

- Classic Tetris gameplay in the terminal
- Real-time movement and rotation of tetromino pieces
- Collision detection and line-clearing
- Score tracking with bonus for clearing multiple lines
- Increasing speed as more pieces are placed

## Controls

- **Left Arrow (←)** → Move piece left
- **Right Arrow (→)** → Move piece right
- **Down Arrow (↓)** → Move piece down faster
- **Z** → Rotate piece

## Scoring System

- **+25 points** for placing each piece
- **Line Clear Bonus:**
  - 1 line = +100 points
  - 2 lines = +200 points
  - 3 lines = +400 points
  - 4 lines = +800 points

## How to Compile & Run

1. Clone this repository:
   ```bash
   git clone https://github.com/yourusername/console-tetris.git
   cd console-tetris
   g++ tetris.cpp -o tetris
   ./tetris
   ```

## Credits & Acknowledgements

This project is inspired by the "Command Line Tetris" tutorial by **Javidx9 (One Lone Coder)**
https://www.youtube.com/watch?v=8OK8_tHeCIA
