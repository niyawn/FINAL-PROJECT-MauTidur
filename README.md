Airport Flight Schedule System (MLL + BST)
==========================================

A C++ console application for managing airline and flight schedules using a
Multi Linked List (MLL-00, 1-to-Many) synchronized with a Binary Search Tree
(BST) indexed by departure time.

Project Structure
- airport.h / airport.cpp : Multi Linked List (listAirline, airline, airplane)
                            and time conversion/formatting helpers
- bst.h / bst.cpp         : Binary Search Tree (node, nodeAdr) indexed by
                            keyHoursMinutes, traversals, metrics, and checkClash()
- main.cpp                : Interactive do-while + switch menu (0-11)
                            synchronizing MLL and BST operations
- airport.cbp             : Code::Blocks project configuration

Data Structures
1. Multi Linked List (MLL-00 1-to-Many)
   - Parent (airline): code, name, country, firstPlane, next
   - Child (airplane): codeDestination, destiny, time (minutes since 00:00),
     capacity, next
   - Search and delete operations use a boolean found flag
     (while (current != nullptr && !found)) without mid-loop break or return.

2. Binary Search Tree (BST)
   - Node (node): keyHoursMinutes, codeDestination, codeAirline, destiny,
     capacity, left, right
   - Duplicate departure times (<=) go to the left subtree; greater values (>)
     go to the right subtree.
   - checkClash() warns when a newly scheduled flight is within 30 minutes of
     an existing departure.

Menu Options (switch)
---------------------
1  - Load sample dataset (3 airlines: GA, JT, QG; 8 flights including 08:30
     clash/duplicate test)
     2  - Add airline (insertFirstAirline, insertLastAirline, or insertAfterAirline)
     3  - Add flight to an airline (validates 0-23 / 0-59, checks clashes, updates
     MLL & BST)
     4  - Search airline by code
     5  - Search flight in MLL (by airline & flight code) or BST (by departure time)
     6  - Delete a flight from both MLL and BST
     7  - Delete an airline and all of its flights from both MLL and BST
     8  - Display all airlines and flights (MLL) with total airline count
     9  - Display flight schedule from BST (In-Order, Pre-Order, Post-Order, or 2D
     Tree View)
     10 - Show BST diagnostics (total flights, height, earliest flight, latest flight)
     11 - Delete all loaded data (deleteAllAirlines + deleteAllBST)
     0  - Exit
