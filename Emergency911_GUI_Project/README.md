# Emergency 911 Dispatch System (GUI)

**Student:** Ushna Bibi (BCS-F25-E35)  
**University:** University of Mianwali  
**Supervisor:** Sir Shahzeb Iqbal

## Requirements
- Windows 10/11
- VS Code
- MSYS2 UCRT64 MinGW-w64 GCC
- VS Code C/C++ extension

## Build in VS Code
Open this folder in VS Code, open Terminal > New Terminal, then run:

```powershell
g++ -std=c++17 -mwindows main.cpp Dispatcher.cpp PriorityQueue.cpp KDTree.cpp Graph.cpp -o Emergency911.exe
```

Run it:

```powershell
.\Emergency911.exe
```

If PowerShell does not find `g++`, add `C:\msys64\ucrt64\bin` to the Windows user Path and restart VS Code.

## GUI use
1. Enter incident description, severity (1-4), and coordinates; click **Add New Incident**.
2. Enter unit name, type, and coordinates; click **Add Response Unit**.
3. Use **View Incidents** and **View Units** to inspect records.
4. Click **Assign Best Unit** to assign a unit to the highest-severity pending incident.
5. Click **Resolve Incident** to resolve the first assigned incident and release its unit.
6. Click **Dispatch Summary** for totals.

## Data structures
- Priority Queue: custom max-heap; severity 4 is highest.
- KD-Tree: 2D point lookup for the nearest available unit. This teaching implementation uses a simple point scan after building the point collection; it demonstrates the nearest-neighbour interface but is not a balanced KD-tree.
- Graph + Dijkstra: six-node weighted demo graph and shortest-cost path.
- AI-assisted scoring: transparent weighted heuristic, not machine learning.

## Files
- `main.cpp`: Windows GUI and button events.
- `Incident.h`: incident record.
- `ResponseUnit.h`: response-unit record.
- `PriorityQueue.h/.cpp`: max-heap.
- `KDTree.h/.cpp`: nearest-unit search.
- `Graph.h/.cpp`: weighted graph and Dijkstra.
- `Dispatcher.h/.cpp`: business logic and text-file storage.
- `database.txt`, `incidents.txt`, `units.txt`: generated when records are saved.

## Important demo limitation
All coordinates, zone connections, and routes are fictional classroom sample data for Mianwali. This is not connected to emergency services, live roads, GPS, or real dispatch operations. The AI score is a simple explainable formula, not a trained AI model.
