# Browser History Management System in C

## Project Description
The Browser History Management System is a menu-driven C programming project that simulates the basic working of a web browser. It allows users to visit websites, navigate backward and forward through browsing history, reopen closed tabs, and search previously visited URLs.

This project is developed using **Data Structures and Algorithms (DSA)** concepts, mainly Doubly Linked Lists and Stacks. A Doubly Linked List is used to maintain browser history and support back and forward navigation. Stacks are used to manage closed tabs and maintain a log of visited URLs.

The main objective of this project is to understand the practical implementation of data structures in real-world applications.

## Features
- Visit and open new URLs.
- Navigate to previous pages using Back.
- Navigate to next pages using Forward.
- Reopen recently closed tabs.
- Search URLs using keywords.
- Display complete browser history.
- View closed tabs using Stack.
- View visited URL logs using Stack.

## Data Structures Used

**1. Doubly Linked List (DLL)**  
Used to maintain browsing history and allow backward and forward navigation between web pages.

**2. Stack**  
Used to store closed tabs and reopen them using the Last In, First Out (LIFO) principle.

**3. Stack for Visited Logs**  
Maintains a record of visited URLs.

## Technologies Used
- Programming Language: C
- Header Files: `stdio.h`, `stdlib.h`, `string.h`
- Concepts: Pointers, Structures, Dynamic Memory Allocation, Linked Lists, Stacks, Functions and String Handling.

## How to Run the Project

1. Download or clone the repository.
2. Open the project in VS Code.
3. Compile the C program using GCC:

```bash
gcc browser_history.c -o browser_history
```

4. Run the program:

```bash
./browser_history
```

On Windows, use:

```bash
browser_history.exe
```

## Learning Outcomes
- Understanding Doubly Linked Lists.
- Implementing Stack operations (Push and Pop).
- Learning dynamic memory allocation using `malloc()` and `free()`.
- Understanding pointers and structures in C.
- Applying DSA concepts to a real-world application.

## Conclusion
This project demonstrates how fundamental data structures can be used to develop a browser history management system. It provides practical knowledge of linked lists, stacks, pointers, and memory management in C programming.

---
**Project Type:** Data Structures and Algorithms (DSA)  
**Language:** C  
**Application:** Browser History Simulation

