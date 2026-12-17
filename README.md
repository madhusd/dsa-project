# Ride-Sharing Dispatch System (C Language + Data Structures & Algorithms)

A menu-driven C console application built for a second-year CSE Data Structures and Algorithms (DSA) project. It demonstrates six core data structures and algorithms working together in a realistic ride-sharing dispatch workflow.

## Implemented DSA Concepts

| # | Concept | Files | Role in the System |
|---|---------|-------|--------------------|
| 1 | **Array + Sliding Window** | `array.h`, `array.c` | Stores hourly ride demand and detects peak-demand intervals in $O(n)$ time. |
| 2 | **Stack (LIFO)** | `stack.h`, `stack.c` | Saves trip assignments (`PUSH`) and rolls back the latest assignment (`POP`), restoring driver availability. |
| 3 | **Circular Queue (FIFO)** | `queue.h`, `queue.c` | Manages incoming passenger ride requests using modulo wrap-around (`(rear + 1) % MAX_REQUESTS`). |
| 4 | **Linked List** | `linkedlist.h`, `linkedlist.c` | Stores registered drivers and rotates fairly (`currentTurn`), skipping busy drivers. |
| 5 | **Binary Search Tree (BST)** | `tree.h`, `tree.c` | Stores geographical zone IDs for fast insertion, searching, and sorted inorder listing. |
| 6 | **Weighted Graph + Dijkstra** | `graph.h`, `graph.c` | Models zones as vertices and roads as weighted edges to compute the shortest pickup and trip routes. |

## Project Structure

```text
ride-sharing-dispatch-system/
├── main.c
├── array.h / array.c
├── stack.h / stack.c
├── queue.h / queue.c
├── linkedlist.h / linkedlist.c
├── tree.h / tree.c
├── graph.h / graph.c
├── Makefile
└── README.md
```

## Preloaded Sample Data

The system starts with ready-to-demo data:
- **6 Geographical Zones (BST & Graph):** `101` (Railway Station), `102` (Airport Terminal), `103` (University Campus), `104` (Downtown Central), `105` (Riverside Mall), `106` (Tech Park)
- **8 Weighted Roads (Graph):** Undirected edges connecting zones with distances in km
- **4 Drivers (Linked List):** `201` Aarav (Available), `202` Priya (Busy — skipped during rotation), `203` Rohan (Available), `204` Sneha (Available)
- **2 Pending Ride Requests (Circular Queue):** `1001` Ananya (`101 -> 106`), `1002` Kabir (`103 -> 104`)
- **12 Hourly Demand Intervals (Array):** `08:00-09:00` through `19:00-20:00`

## How to Compile and Run in VS Code using GCC

### Prerequisites
1. Install **GCC** (on Windows, install **MinGW-w64** via MSYS2 or WinLibs and add its `bin` folder to your `PATH`; on Linux/macOS, install `gcc` or Xcode Command Line Tools).
2. Open the `ride-sharing-dispatch-system` folder in **VS Code** (`File -> Open Folder...`).
3. Open the VS Code integrated terminal (`Ctrl + \``).

### Option A: Compile directly with GCC (works everywhere, including Windows PowerShell)

```bash
gcc -Wall -Wextra -std=c11 main.c array.c stack.c queue.c linkedlist.c tree.c graph.c -o dispatch_system
```

Run on Windows (PowerShell / CMD):
```powershell
.\dispatch_system.exe
```

Run on Linux / macOS:
```bash
./dispatch_system
```

### Option B: Using `make` (Linux / macOS / MSYS2)

```bash
make
./dispatch_system
```

## Sample Walkthrough (Inputs & Expected Outputs)

### 1. View Driver Rotation (`4`) and Assign Driver (`5`)
- **Input:** `4` then `5`
- **Expected Behavior:**
  - Option `4` displays all 4 drivers with `<-- NEXT` pointing to `201 Aarav Sharma`.
  - Option `5` dequeues Request `#1001` (Ananya Rao, `101 -> 106`), assigns `201 Aarav Sharma`, advances `<-- NEXT` past busy driver `202 Priya Nair` to `203 Rohan Verma`, computes Dijkstra pickup (`0 km`) and trip (`14 km`), and pushes Trip `#5001` onto the Stack.

### 2. Rollback Latest Trip (`7`)
- **Input:** `7`
- **Expected Output:**
  - Pops Trip `#5001` from the Stack and restores Driver `201 Aarav Sharma` to `Available` at Zone `101`.

### 3. Detect Peak Ride Demand (`8`)
- **Input:** `8` followed by window size `3`
- **Expected Output:**
  - Checks all contiguous 3-hour windows via the Sliding Window algorithm and finds indices `8..10` (`35 + 60 + 58 = 153`):
  - **Peak Demand Window:** `16:00-17:00 to 18:00-19:00 (indices 8..10)`
  - **Total Requests:** `153 (Avg: 51.00 requests/slot)`
  - **Suggested Surge:** `2.0x pricing`

### 4. Shortest Route using Dijkstra (`11`)
- **Input:** `11`, Start Zone `101`, Destination Zone `106`
- **Expected Output:**
  - `Shortest Path : 101 -> 102 -> 104 -> 105 -> 106`
  - `Total Distance: 14 km`
