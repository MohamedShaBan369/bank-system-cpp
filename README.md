# Bank Management System | C++

A console-based Bank Management System developed using C++ as a practical application of core programming concepts, problem-solving techniques, and structured software design.

The project simulates essential banking operations while managing client records through file handling and in-memory data structures.

## Overview

The system allows users to manage bank clients and perform basic financial transactions through an interactive menu-driven interface.

Client data is loaded from a text file into a `vector` for runtime operations, then saved back to the file to maintain data persistence between program executions.

## Features

- Client Management
  - Display all registered clients.
  - Add new clients with unique account numbers.
  - Delete existing client records.
  - Update client information.
  - Search for clients by account number.

- Banking Transactions
  - Deposit money into client accounts.
  - Withdraw money with balance validation.
  - Display individual client balances.
  - Calculate and display total bank balances.

- Data Persistence
  - Load client records from a text file.
  - Parse and convert stored records into structured C++ objects.
  - Save updated client information back to the file.

- Interactive Interface
  - Menu-driven navigation.
  - Separate screens for client management and transactions.
  - Confirmation before executing financial operations.

## Technical Concepts Applied

- C++ Structures (`struct`)
- Functions and modular programming
- Enumerations (`enum`)
- Vectors and STL Iterators
- References and pass-by-reference
- File handling using `fstream`
- String manipulation and parsing
- Input handling and validation
- Searching and updating records
- Separation of program responsibilities

## Technologies

- C++
- Standard Template Library (STL)
- File Handling (`fstream`)
- Visual Studio Code
- GCC / MinGW

## What I Learned

Building this project strengthened my understanding of how different C++ concepts work together in a practical application.

One of the most valuable lessons was understanding the difference between modifying a copied object and modifying the original object through references and iterators.

It also helped me practice managing data across memory and files, organizing program logic into reusable functions, and debugging real implementation issues.

---

Project Type: Console Application  
Language: C++  
Learning Track: Programming Advices — Abu-Hadhoud
