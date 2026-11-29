# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)
Made By:
Muhammad Sharjeel 26i-2522
Muhammad Harris 26i-0137



## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`) and configuration (`initial-state.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`) and documentation.

## Build Instructions(This is Bash Command to run the game.) (g++ C++17)
```bash
mkdir out -Force
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/main_core.cpp src/core/level.cpp src/core/simulator.cpp src/core/physics.cpp src/core/switches.cpp src/core/logger.cpp src/core/util.cpp src/core/viewer_iface_core.cpp -o last_train.exe
./last_train



```
## Directory Structure

PF-Project-TheLastTrain-{26i-2522}-{26i-0137}/
├── include/
│   ├── config.h
│   ├── state.h
│   ├── level.h
│   ├── simulator.h
│   ├── physics.h
│   ├── switches.h
│   ├── logger.h
│   ├── util.h
│   └── viewer_iface.h
├── src/
│   └── core/
│       ├── main_core.cpp
│       ├── level.cpp
│       ├── simulator.cpp
│       ├── physics.cpp
│       ├── switches.cpp
│       ├── logger.cpp
│       ├── util.cpp
│       └── viewer_iface_core.cpp
├── data/
│   ├── building.txt
│   ├── initial-state.txt
│   └── test_deterministic.txt
├── out/
│   ├── savegame.txt
│   └── game_summary.txt
├── docs/
│   ├── Project_Diagram.jpg
│   ├── Flowchart.png
│   └── ConsoleUI.png
├── README.md
└── TheLastTrain-{RollNo1}-{RollNo2}.pptx


## 1. Project Description

**THE LAST TRAIN** is a text-based rescue and exploration simulation game developed using C++17. The game takes place inside a five-floor building where the player must explore different rooms, collect useful items, solve puzzles, unlock restricted areas, and complete rescue missions.

The main objective is to rescue an injured passenger and a cat, restore the lift system, prepare the train, and successfully board it before the available energy or time runs out.

The game focuses on problem-solving, logical thinking, resource management, and the practical application of programming concepts.

---

## 2. Main Objectives

The player must complete the following objectives:

- Explore the five-floor building.
- Collect keys, clues, tools, and other useful items.
- Unlock restricted rooms and cabinets.
- Solve the security code puzzle.
- Restore the second lift by installing the required fuse and collecting the lift pass.
- Rescue the injured passenger using the Medical Kit.
- Secure the cat using the Cat Carrier.
- Obtain the Train Key.
- Reach the train platform.
- Prepare and board the train successfully.

---

## 3. Game Features

### Building Exploration
- Five floors with four rooms on each floor.
- Different room types and interactive locations.
- Doors, windows, stairs, and lift connections.
- Restricted areas that require specific keys or items.

### Inventory System
- Collect and store important items.
- Use collected items to solve puzzles and complete objectives.
- Remove used items from the inventory when required.

### Puzzle System
- Collect three numerical clues.
- Use the clues to discover the security code.
- Unlock the cabinet to obtain the Train Key.
- Install the fuse at the control panel to restore the second lift.

### Resource Management
The game uses three main resources:

- **Energy:** Decreases when the player performs actions.
- **Time:** Decreases as the player explores and interacts with the environment.
- **Score:** Increases when the player completes important objectives.

### Rescue Missions
- Rescue the injured passenger.
- Secure the cat.
- Prepare and board the train.

### Save and Load System
- Save the current game progress.
- Load a previously saved game.
- Continue the mission from saved progress.

### Mission Conditions
- The game can end in success or failure.
- The player must manage energy and time carefully.
- Mission completion depends on achieving the required objectives.

---

## 4. Technologies and Concepts Used

The project is developed using **C++17** and applies the following programming concepts:

- Variables and data types
- Conditional statements
- Loops
- Functions
- Arrays
- Pointers
- Structures
- Pass by value and pass by reference
- Dynamic memory management
- File handling
- Modular programming
- Input validation
- ASCII-based map representation

---

## 5. Project Directory Structure

The project is organized into separate folders to make the code easier to manage and maintain.

```text
THE-LAST-TRAIN/
│
├── include/
│   ├── config.h
│   ├── state.h
│   ├── level.h
│   ├── simulator.h
│   ├── physics.h
│   ├── switches.h
│   ├── logger.h
│   ├── util.h
│   └── viewer_iface.h
│
├── src/
│   └── core/
│       ├── main_core.cpp
│       ├── level.cpp
│       ├── simulator.cpp
│       ├── physics.cpp
│       ├── switches.cpp
│       ├── logger.cpp
│       ├── util.cpp
│       └── viewer_iface_core.cpp
│
├── data/
│   ├── building.txt
│   └── initial-state.txt
│
├── out/
│
├── docs/
│
├── README.md
└── last_train.exe
```

**Folder descriptions:**

- `include/`: Contains header files and declarations.
- `src/core/`: Contains the main implementation and game logic.
- `data/`: Contains the building map and initial game state.
- `out/`: Stores generated output files, depending on the program configuration.
- `docs/`: Contains project documentation and related materials.
- `README.md`: Provides information about the project.

---

## 6. Important Data Files

| File | Purpose |
|---|---|
| `building.txt` | Stores the building map and room information. |
| `initial-state.txt` | Stores the initial game state and starting resources. |
| `savegame.txt` | Stores the saved game progress. |
| `game_summary.txt` | Stores the final game summary and results. |

The save and summary files may be generated when the game is executed.

---

## 7. How to Compile the Project

### Requirements

- A C++ compiler that supports C++17.
- GCC or MinGW compiler.
- Windows, Linux, or another supported operating system.
- A terminal or command prompt.


## 8. How to Run the Game

After successful compilation, run the executable.

**Windows PowerShell:**

```powershell
.\last_train.exe
```

**Linux:**

```bash
./last_train
```

Make sure the required data files are available at the paths expected by the program.

---

## 9. How to Play

The general gameplay sequence is:

1. Launch the game.
2. Start a new game or load an existing saved game.
3. Explore the building and inspect different rooms.
4. Collect useful objects and numerical clues.
5. Unlock restricted areas using the required keys.
6. Solve the cabinet code puzzle.
7. Collect the Medical Kit and rescue the injured passenger.
8. Collect the Cat Carrier and secure the cat.
9. Collect the Fuse and Lift Pass.
10. Install the Fuse at the Control Panel.
11. Obtain the Train Key.
12. Reach the train platform.
13. Prepare and board the train to complete the mission.

The player must carefully manage energy and time throughout the mission.

---

## 10. Resource and Scoring System

The game uses a resource-based system to make exploration challenging.

| Resource | Description |
|---|---|
| Energy | Represents the player's available energy. |
| Time | Represents the remaining time to complete the mission. |
| Score | Represents the player's achievements and completed objectives. |

Important actions such as movement, inspection, collecting objects, and using items may consume energy and time.

Completing objectives rewards the player with score points.

---

## 11. File Handling

File handling is used to manage game data and preserve progress.

The project uses file operations for:

- Reading the building map.
- Loading the initial game state.
- Saving the current game progress.
- Loading previously saved progress.
- Generating a final game summary.

This allows the game to maintain information between different executions.

---

## 12. Testing

The project should be tested under different situations to verify that the game works correctly.

Important test scenarios include:

- Starting a new game.
- Loading a saved game.
- Moving between connected rooms.
- Attempting to enter restricted areas without the required key.
- Collecting and using inventory items.
- Entering the correct and incorrect security codes.
- Installing the Fuse.
- Rescuing the passenger.
- Securing the cat.
- Reaching the train platform.
- Running out of energy or time.
- Saving and loading game progress.

---

## 13. Learning Outcomes

Through this project, we applied important programming concepts in a practical way.

The project helped us understand:

- How to divide a large program into smaller modules.
- How to use functions to organize program logic.
- How to work with arrays, pointers, and structures.
- How to read and write data using files.
- How to manage game states and resources.
- How to validate user input.
- How to solve problems using logical conditions and algorithms.
- How to test and debug a multi-file C++ project.

---

## 14. Conclusion

THE LAST TRAIN demonstrates the practical use of C++ programming concepts through an interactive rescue simulation game.

It combines building exploration, inventory management, puzzle solving, resource management, file handling, and mission-based gameplay.

The project provides experience in developing a structured, modular C++ application while improving problem-solving, debugging, and programming skills.

---

## 15. Contributors

**Project Name:** THE LAST TRAIN

**Course:** Programming Fundamentals

**Language:** C++17

**Project Type:** Text-Based Rescue Simulation Game

**Team Members:**
- Muhammad Sharjeel.
- Muhammad Harris.


**Version:** 1.0

**Status:** Final Project Submission