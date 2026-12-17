# 🐍 AI-Powered Snake

A grid-based Snake game built using **C++** and the **raylib** graphics library. You play it like normal Snake, but eating a special power-up fruit lets an AI take over and steer for 10 seconds using the **A\*** pathfinding algorithm.

This is my final project for VGP230 (2D Game Development) at LaSalle College Vancouver. It combines two of my earlier projects: the playable snake from [SnakeGame_V1](https://github.com/Gudeyori/SnakeGame_V1), and the nodes, hotzones and A\* from [AiSnake_V2](https://github.com/Gudeyori/AiSnake_V2).

## 🎮 Overview

<img width="794" height="844" alt="FinalSnakeBoi" src="https://github.com/user-attachments/assets/c97ae145-144e-4577-abc1-0a32098d2565" />

Collect fruit to grow longer, and avoid the walls and your own body. The yellow areas on the grid are **hotzones**, which cost more to travel through. They don't affect you while you are playing, but the AI takes them into account and goes around them when that is cheaper.

## ✨ Features

- **Human and AI Modes:** You steer until you eat a power-up, then the AI steers for 10 seconds.
- **AI Power-Up:** A blue fruit appears after every 5 regular fruits.
- **Weighted Hotzones:** Every cell has a cost from 1 to 5, and hotzones are placed randomly each game.
- **A\* Pathfinding:** The AI finds a new path before every move.
- **Path Display:** Hold `C` to see the path A\* found and its total cost.
- **Three Grid Sizes:** Switch between 10x10, 20x20 and 32x32 at any time.
- **Info Bar:** Shows the cost legend, score, current mode and the time left in AI mode.
- **Pause and Restart:** Pause at any time, or restart with a new layout.

## 🕹️ Controls

| Key | Action |
|:---:|---|
| `↑` `↓` `←` `→` | Steer the snake |
| `1` | 10x10 grid (restarts the game) |
| `2` | 20x20 grid (restarts the game) |
| `3` | 32x32 grid (restarts the game) |
| `C` (Hold) | Show the A\* path and its cost |
| `P` | Pause / Resume |
| `R` | Restart with new hotzones |
| `ESC` | Close Game |

### What's on the grid

| Color | Meaning |
|---|---|
| Orange and beige | The snake's head and body |
| Red | Regular fruit |
| Blue | AI power-up fruit |
| Yellow shading | Hotzones, where brighter means a higher cost |

## 🤖 The AI Power-Up

After every 5 regular fruits, a blue power-up appears on the grid next to the regular fruit. It stays there until it is eaten, and there is never more than one.

Eating it:

- Grows the snake and adds to the score, like a regular fruit.
- Lets the AI steer for **10 seconds**. The bar shows the time left, and pausing the game also pauses the timer.
- Makes the snake move twice as fast until the time is up.

The arrow keys do nothing while the AI is in control. If the AI eats another power-up, the timer goes back to 10 seconds. When the time runs out, you take over again with the same snake, score and position.

## 🚀 Getting Started

### Prerequisites

- **Windows** with **Visual Studio 2026** and the *Desktop development with C++* workload.
- **raylib 6.2.0**, which is installed through NuGet (`packages.config`).

### Build and Run

1. Clone the repository:

   ```bash
   git clone https://github.com/Gudeyori/SnakeGame_Final.git
   ```

2. Open `SnakeGame_Final.slnx` in Visual Studio.

3. Right-click the solution and choose **Restore NuGet Packages** to download raylib.

4. Set the platform to **x64**.

5. Press `Ctrl + F5` to build and run the game.

## ⚙️ How It Works

### Weighted Grid

The grid is a 2D vector of `Node` objects. Every node has a **weight**, which is the cost of stepping onto it. Normal cells cost 1.

`CreateHotZones()` picks a random center with a cost of 5, then spreads outward with a queue. The cost drops by 1 with each step away from the center:

```text
1 1 1 1 2 1 1 1 1
1 1 1 2 3 2 1 1 1
1 1 2 3 4 3 2 1 1
1 2 3 4 5 4 3 2 1
1 1 2 3 4 3 2 1 1
1 1 1 2 3 2 1 1 1
1 1 1 1 2 1 1 1 1
```

Where hotzones overlap, each cell keeps the higher cost. Bigger grids get more hotzones:

| Grid | Hotzones |
|:---:|:---:|
| 10x10 | 1 to 2 |
| 20x20 | 3 to 5 |
| 32x32 | 3 to 7 |

### A* Pathfinding

A\* keeps a **priority queue** of nodes to check, and always picks the one with the lowest `fCost`:

| Cost | Meaning |
|:---:|---|
| `gCost` | Total cost from the snake's head so far |
| `hCost` | Estimated distance to the fruit (Manhattan distance: rows away + columns away) |
| `fCost` | `gCost + hCost` |

**Why A\*?** BFS and DFS ignore the cost of each cell, so they would walk straight through a hotzone. Dijkstra does use the costs, but it searches in every direction. A\* uses the costs too, and its estimate guides the search toward the fruit, so it usually checks fewer nodes. Manhattan distance works well here because the snake can only move in four directions, and every step costs at least 1.

**Weighted cells:** moving to a neighbor adds that neighbor's weight, so the AI compares total cost and not the number of steps:

```cpp
float tentativeCost = current->gCost + neighbor->weight;
```

For example, with a hotzone directly between the snake and the fruit:

| Route | Moves | Total cost |
|---|:---:|:---:|
| Straight through the hotzone | 8 | 24 |
| Around it (chosen by A\*) | 14 | **15** |

**Body collisions:** before each search, every cell covered by the snake's body, including the tail, is marked as `blocked`, and A\* skips blocked nodes. They are unblocked right after, because the snake is about to move.

### AI Mode

Before every move, the AI:

1. Runs A\* to the regular fruit, and to the power-up if there is one, then keeps the cheaper path.
2. Takes only the **first step** of that path.
3. Starts over on the next move, because the snake and fruit may have changed.

If the body blocks every path, the AI keeps going straight if that is safe. Otherwise it turns to any safe side, and tries to find a path again on the next move. If no move is safe, the game ends normally.

### Known Limitations

- The AI finds a path for the current moment and doesn't plan ahead, so a long snake can trap itself.
- A node's cost can change while it is still waiting in the A\* queue. Because of this, a path is occasionally slightly more expensive than the cheapest one.

## 📂 Project Structure

```text
SnakeGame_Final/
│
├── SnakeGame_Final.slnx      # Visual Studio solution
├── README.md                 # Project documentation
└── Final/
    ├── main.cpp              # Program entry point and game loop
    ├── GameManager.h/.cpp    # Game state, grid, hotzones, power-ups and AI steering
    ├── Pathfinding.h/.cpp    # A* search
    ├── Snake.h/.cpp          # Snake movement, growth and collisions
    ├── Fruit.h/.cpp          # Fruit spawning and drawing
    ├── Node.h/.cpp           # A single grid cell (position, weight and path costs)
    ├── Display.h/.cpp        # Window, drawing and the info bar
    └── packages.config       # NuGet package config (raylib)
```

## 🛠️ Credits

- **[raylib](https://www.raylib.com/)** by Ramon Santamaria and contributors – Graphics, keyboard input and window management. Used under the zlib/libpng license.
- **Standard C++ Library** – Uses `std::vector`, `std::queue`, `std::priority_queue`, `std::string` and `std::reverse`.

No third-party art or sound is used.

## 👨‍💻 Author

Created by [Gudeyori](https://github.com/Gudeyori) as a student programming project.

---

**Thanks for checking out my AI-Powered Snake game!** 🐍
