# Flight Management System

## Project Overview
This is a C++ based Flight Management System developed as a Data Structures and Algorithms project.

The system manages flight information and provides different operations using data structures such as Binary Search Tree, Max-Heap, and Graph.

## Data Structures Used

- **Binary Search Tree (BST):** Stores and manages flight records.
- **Max-Heap:** Manages flight priorities based on their status and delay time.
- **Graph:** Represents connections between cities through available flights.

## Project Files

| File Name | Description |
|---|---|
| `main.cpp` | Main source code of the project |
| `flights.txt` | Stores flight records used by the BST |
| `priority_flights.txt` | Stores flight records and priority information for the Max-Heap |
| `postponed.txt` | Stores postponed flight records |

## Flight Information

Each flight record contains:

- Flight ID
- Source
- Destination
- Airline
- Departure Time
- Arrival Time
- Duration
- Ticket Price
- Flight Status

The priority file also stores delay minutes and priority score.

## Flight Priority System

Flights are assigned priority scores according to their status:

- Emergency: 300 + delay minutes
- Delayed: 200 + delay minutes
- Scheduled: 100 + delay minutes

Higher priority scores are handled first by the Max-Heap.

## Note About postponed.txt

The `postponed.txt` file is intentionally empty initially because no flights have been postponed yet. It can store postponed flight records when the corresponding operation is performed.

## Technologies Used

- C++
- Data Structures and Algorithms
- File Handling
- Visual Studio 2022

## How to Run

1. Open the project in Visual Studio 2022.
2. Make sure the required text files are placed in the project directory used by the program.
3. Build and run the C++ project.
4. Use the menu to perform the available flight management operations.

---

**Project:** Flight Management System  
**Language:** C++  
**IDE:** Microsoft Visual Studio 2022