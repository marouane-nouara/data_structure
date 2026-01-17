# EV & Charging Stations — C11 Starter V2 (Data Structures)

This V2 integrates CSV/JSON loaders wired in `Makefile` and `main.c`.

## Project Structure

```
.
├── src/           # Source files (.c)
├── include/       # Header files (.h)
├── data/          # Data files (CSV, JSON)
├── build/         # Object files (generated)
├── Makefile       # Build configuration
└── README.md      # This file
```

## Prerequisites

- **GCC compiler** (version supporting C11 standard)
- **Make** utility
- **Windows/Linux/macOS** compatible build system

## How to Build

1. **Compile the project:**
   ```bash
   make
   ```
   This will:
   - Create the `build/` directory if it doesn't exist
   - Compile all source files from `src/` into object files
   - Link the executable `chargecraft`

2. **Clean build artifacts (optional):**
   ```bash
   make clean
   ```
   This removes the `build/` directory and the `chargecraft` executable.

3. **Rebuild from scratch:**
   ```bash
   make rebuild
   ```
   This performs a clean build (equivalent to `make clean && make`).

## How to Run

After building, execute the program:

```bash
./chargecraft
```

On Windows (PowerShell):
```powershell
.\chargecraft
```

On Windows (Command Prompt):
```cmd
chargecraft
```

The program will:
- Load and process charging station events
- Display event processing results
- Show MRU (Most Recently Used) lists for vehicles
- Display the AVL tree structure of stations
- Build and display a hierarchical n-ary tree
- Perform Top-N queries with postfix rule evaluation
- Clean up resources before exiting

## Components

### Data Structures
- `events.h/.c` — tiny event stream
- `slist.h/.c` — MRU SList (head-only)
- `queue.h/.c` — FIFO of Event
- `stack.h/.c` — stack for postfix rules
- `station_index.h/.c` — AVL stations index
- `nary.h/.c` — n-ary tree (skeleton + BFS print)

### Loaders
- `csv_loader.h/.c` — load stations from CSV (IRVE-like)
- `json_loader.h/.c` — load stations from JSON (minimal format)

### Application
- `main.c` — demo: load CSV/JSON → ingest events → show AVL/MRU
- `rules.c` — postfix evaluator (example)
