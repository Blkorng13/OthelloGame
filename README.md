# Othello Game

A desktop implementation of the classic **Othello / Reversi** board game developed in **C++** using the **Qt6 Widgets framework**.  
The application includes full game logic, an interactive graphical interface, timed turns, and persistent leaderboard tracking.

---

## Screenshots


### Start 
![Game Board](screenshots/NewGame.png)

### Game Board
![Game Board](screenshots/GameStart.png)

### Gameplay
![Gameplay](screenshots/GameInProgress.png)

### Leaderboard
![Leaderboard](screenshots/Leaderboard.png)

---

## Features

- 8×8 Othello board rendered with **QGraphicsScene** and custom `OthelloTile` items  
- Turn-based gameplay with valid-move enforcement and automatic tile flipping  
- **30-second turn timer** with visual countdown and red warning under 10 seconds  
- Pause / Resume gameplay  
- Quit Game + New Game options  
- **Start Game Dialog** with player name entry and validation  
- Persistent **Leaderboard** saved to CSV including:
  - Games played  
  - Wins  
  - Win percentage  
  - Sorted top-10 display  
- **Game Over dialog** showing winner and option to start a new game  
- Responsive graphical interface with real-time status updates and countdown display  

---

## Technical Skills Demonstrated

- Object-oriented design and modular architecture in **C++**
- GUI development using **Qt6 Widgets**
- Event-driven programming using **signals and slots**
- Game state management and move validation logic
- File I/O and **CSV data persistence**
- Timer-based UI updates and user feedback
- Implementation of custom graphics items using `QGraphicsScene`

---

## How to Run

1. Open the project in **Qt Creator**  
2. Configure with **CMake**  
3. Build the project  
4. Press **Run** to launch the application

---

## How to Play

1. Launch the game  
2. Enter player names or use defaults  
3. Black moves first  
4. Click on a valid square to place a disk  
5. Timer expiration automatically skips a turn  
6. Game ends when no moves remain for both players  
7. Winner is recorded in the leaderboard

---

## Leaderboard

Leaderboard data is stored in a CSV file within the project directory and automatically updates after each completed game.

---

## Academic Context

Originally developed as part of the **University of Colorado Boulder CSPB “Game Night”** assignment.

---

## Author

Roger Ocker