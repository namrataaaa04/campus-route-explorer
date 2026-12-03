# Campus Route Explorer

A menu-driven **Data Structures** project in **C (C11)** demonstrating **Graphs (Adjacency Matrix)**, **Breadth-First Search (BFS)**, **FIFO Queue**, and **Arrays** to explore reachable locations and shortest-hop routes across a university campus map.

**Institution:** Uttaranchal Institute of Technology, Uttaranchal University, Dehradun  
**Course:** B.Tech. Computer Science and Engineering (2nd Year, CSE 6) — Batch-8  
**Subject:** Data Structures (`[SUBJECT CODE]`)  
**Guide:** `[GUIDE NAME]`  

## Team Members (Batch-8)
- **Manish Kumar Yadav** — Roll No. 36
- **Namrata Khare** — Roll No. 37
- **Nawaneeth Jonnada** — Roll No. 38
- **Nehal Giri Goswami** — Roll No. 39
- **Nikhil Kandwal** — Roll No. 40

## Features
1. **View All Campus Locations:** Lists all 8 campus locations with ID, short code, name, category, and direct path degree.
2. **Add Path Between Two Locations:** Dynamically connects two campus locations in the symmetric adjacency matrix with validation against invalid IDs, self-loops, and duplicates.
3. **Remove / Block a Path:** Simulates pathway closures for maintenance and updates connectivity.
4. **Display Campus Graph (Adjacency Matrix):** Prints the 2D `adjMatrix` (`1` = direct path, `0` = no direct path) and direct neighbor summary.
5. **Perform BFS Traversal:** Uses an array-based FIFO `Queue` to explore all reachable locations level by level and print hop distances.
6. **Check Destination Reachability & Route:** Verifies point-to-point reachability and reconstructs the shortest-hop path via a `parent[]` array.
7. **CSV Query Logging:** Appends every BFS traversal and reachability query with a timestamp to `route_queries_log.csv`.

## Repository Contents
- `campus_route_explorer.c` — Complete C source code
- `2nd_CSE'6'_Data_Structure_BATCH-8_Campus_Route_Explorer_.docx` — Full project report
- `2nd_CSE'6'_Data_Structure_BATCH-8_Campus_Route_Explorer_.pptx` — 18-slide project presentation
- `diagrams/` — Flowchart, architecture, transition diagrams, and graphical analysis charts
- `route_queries_log.csv` — Sample query log output

## Compile and Run
```bash
gcc -Wall -Wextra -std=c11 campus_route_explorer.c -o campus_route_explorer
./campus_route_explorer
```
On Windows (PowerShell/CMD):
```powershell
gcc -Wall -Wextra -std=c11 campus_route_explorer.c -o campus_route_explorer.exe
.\campus_route_explorer.exe
```

## Verification
Compiled with `gcc 16.2.0` (`-Wall -Wextra -std=c11`) with zero warnings and verified across **22 test cases** (location display, matrix visualization, BFS traversal, dynamic path addition/removal, reachability checks, non-numeric input handling, and CSV logging).
