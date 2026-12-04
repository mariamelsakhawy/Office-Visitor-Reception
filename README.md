# Office Visitor Reception System

## Project Overview

The Office Visitor Reception System is a C++ console application designed to manage visitors in an office reception area.

The system helps receptionists organize visitors waiting for check-in, manage meeting rooms, store visitor information, and record checkout details.

The project uses four main data structures: Queue, Stack, Linked List, and Binary Search Tree (BST).

## Project Information

- **Course:** CS212 – Data Structures
- **Section:** 7200
- **Project Number:** 70
- **Project Title:** Office Visitor Reception System
- **Programming Language:** C++

## Team Members

| Student Name | University ID | Responsibility |
|---|---|---|
| Mariam Yehia Elsakhawy | 200082398 | Report, README File, GitHub |
| Farah Adel Elagry | 200081757 | Linked List |
| Ahmed Saeed Moawad | 200091100 | Stack |
| Wael Elsayed Mohamed | 200085536 | Queue |
| Ahmed Khaled Kamal | 200091089 | Binary Search Tree (BST) |
| Ahmed Mahmoud Abdelmaqsoud | 200070045 | Main Menu, Integration, Testing |

## Data Structures Used

### 1. Queue
Used to manage visitors waiting for check-in according to the FIFO principle (First In, First Out).

**Main Operations:**
- Enqueue
- Dequeue
- Peek
- Display

### 2. Stack
Used to store visitor checkout records according to the LIFO principle (Last In, First Out).

**Main Operations:**
- Push
- Pop
- Peek
- Display

### 3. Linked List
Used to manage meeting rooms and their information, including room ID, room name, capacity, and availability.

**Main Operations:**
- Add Room
- Search Room
- Update Room
- Delete Room
- Book Room
- Release Room

### 4. Binary Search Tree (BST)
Used to store and manage visitor information using the visitor ID as the key.

**Main Operations:**
- Insert Visitor
- Search Visitor
- Delete Visitor
- Inorder Traversal
- Preorder Traversal

## Main Features

- Add visitors to the waiting queue.
- Manage visitor information.
- Add, search, update, and delete meeting rooms.
- Find available meeting rooms.
- Check visitors in and assign available rooms.
- Check visitors out and release their rooms.
- Store checkout records using a stack.
- Validate user input.

## System Workflow

1. The receptionist adds meeting rooms to the system.
2. Visitors are added to the waiting queue.
3. The system checks whether a meeting room is available.
4. If a room is available, the next visitor is checked in and assigned a room.
5. Visitor information is stored or retrieved using the BST.
6. During checkout, the assigned room is released.
7. The checkout record is stored in the stack.

If no meeting room is available, the visitor remains in the waiting queue until a room becomes available.
## How to Compile and Run

### Requirements
- GCC or MinGW C++ Compiler.
- C++11 or later.

### Compilation

Open the terminal in the main project folder and compile the program using:

```bash
g++ -std=c++11 source_code/main.cpp -o reception
