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

## Build & Run

```bash
make
./ev_demo
```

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
