CS212 - Data Structures | Fall 2026-2027
Project 96: Cleaning Service Dispatcher
Misr University for Science and Technology - College of Information Technology
=====================================================================

1. WHAT THE PROGRAM DOES
------------------------
A menu-driven C++ console application that dispatches cleaning requests.
Customers submit requests (home, pool or car cleaning). The admin assigns each
request to the first available worker, completes it, and keeps a history of the
completed visits.

Source files (Source_Code/):
    main.cpp   the whole program in one file: all classes, the insertion sort and main()

Data structures (all implemented manually, no STL containers for them):
  - Stack        class finishedrequststack   history of completed visits (LIFO)
  - Queue        class requestqueue          pending requests and assigned requests
                                             (two objects, circular array, FIFO)
  - Linked list  class listOFstaff           staff availability records
  - BST          class bstrequest            request lookup by ID, status record
  - Search/sort  sequential search (staff list), BST search (requests),
                 insertion sort of the pending queue by price (sortrequests)

2. REQUIREMENTS
-----------------------------
A C++11 (or newer) compiler, for example g++, clang++ or Visual Studio.
The program only uses <iostream> and <string>. No other libraries are needed.

3. HOW TO COMPILE
------------------------------
Linux / macOS / MinGW:
    g++ -std=c++11 -Wall -Wextra -o dispatcher Source_Code/*.cpp

Visual Studio:
    Create an empty Console App project, add main.cpp and sortrequests.cpp from
    Source_Code (the .h files are found automatically), then Build.

Note: the compiler prints one warning in sortrequests (suggest parentheses
around && within ||). It does not affect the result.

4. HOW TO RUN
--------------------------------
Linux / macOS:   ./dispatcher
Windows:         dispatcher.exe

Admin password: 12345

At start-up five staff members are preloaded:
    1 saif (available)   2 Esaf (available)   3 Khaled (busy)
    4 Omar (available)   5 Anton (busy)

5. MENUS
---------------------------------
Main menu:   1 Customer   2 Admin (password)   3 Exit

Customer:    name, address, service (1 Home cleaning 1000, 2 Pool cleaning 1870,
             3 Car cleaning 790), then 1 confirm or 2 cancel.
             The request ID is generated automatically and shown to the customer.

Admin menu (option 18 returns to the main menu):
     1  Sort requests (pending queue by price, highest first)
     2  Assign Request (front pending request to the first available worker)
     3  Complete Request (front assigned request, worker released, saved in history)
     4  Display Pending Request
     5  Display Completed Visits (newest first)
     6  Pop last completed visit
     7  Top of completed visit
     8  Front pending request
     9  Add Staff
    10  Delete Staff (a busy worker cannot be deleted)
    11  Search Staff
    12  Display Staff
    13  Find Available Worker
    14  Change staff status
    15  Search Request by ID
    16  Delete Request by ID (a completed request cannot be deleted)
    17  Display requests tree (inorder / preorder / postorder)
    18  Back to main menu

6. QUICK DEMONSTRATION
----------------------------------------
  1. Main menu 1 (Customer): enter a name, an address, service 1, confirm with 1.
  2. Main menu 2 (Admin), password 12345.
  3. Option 4  - the request is pending.
  4. Option 2  - it is assigned to the first available worker (saif).
  5. Option 3  - it is completed and the worker is released.
  6. Option 5  - it appears in the history.   Option 15 - search it by ID.
  7. Option 18, then main menu 3 to exit.

7. LIMITS (see Section 10.3 of the report)
------------------------------------------
  - The pending queue, assigned queue and history each hold at most 100 requests.
  - Data is kept in memory only; request IDs start at 1 on every run.
  - The BST is not self-balancing (IDs are generated in increasing order).
  - The admin password is fixed in the source code.
8. TEAM
-----------------------------------------
    Khaled Tarek Ghaly     200082323   Linked list
    Omar Ragab Abbas       200075444   int main
    Anton Samuel Rasmi     200072082   int main
    Saif Khaled Elfalaky   200086942   Stack
    Esaf Osama             200077039   Queue
    BST and insertion sort: shared by all members.
