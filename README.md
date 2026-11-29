# Office Visitor Reception System

CS212 - Data Structures | Project 70 | Section 7200
Misr University for Science & Technology

## Description
A menu-driven C++ console application that manages visitors at an office reception.
- Stack (array-based): recent visitor checkouts (LIFO)
- Queue (linked nodes): visitors waiting for check-in (FIFO)
- Linked List: meeting room records and booking
- Binary Search Tree: visitor lookup, add and delete by ID
- Insertion Sort: visitors displayed sorted by name

All data structures are implemented manually (no STL containers).

## Team
| Member | ID | Part |
|---|---|---|
| Mariam Yehia Elsakhawy | 200082398 | Report, README, GitHub |
| Farah Adel Elagry | 200081757 | Linked List |
| Ahmed Saeed Moawad | 200091100 | Stack |
| Wael Elsayed Mohamed | 200085536 | Queue |
| Ahmed Khaled Kamal | 200091089 | BST |
| Ahmed Mahmoud Abdelmaqsoud | 200070045 | Main menu, integration, testing |

## How to Compile and Run
g++ source_code/main.cpp -o reception
./reception        (on Windows: reception.exe)

## Folder Structure
- source_code/ : .cpp and .h files
- report/ : project report
- screenshots/ : labeled execution screenshots
- tests/ : test cases
